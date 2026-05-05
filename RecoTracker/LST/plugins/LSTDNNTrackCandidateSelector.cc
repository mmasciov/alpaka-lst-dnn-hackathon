#include "FWCore/Framework/interface/stream/EDProducer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/EventSetup.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"

#include "HeterogeneousCore/AlpakaInterface/interface/config.h"
#include "HeterogeneousCore/AlpakaInterface/interface/Queue.h"

#include "RecoTracker/LSTCore/interface/TCFeatureSoA.h"
#include "RecoTracker/LSTCore/interface/DNNKernel.h"

// LST data format
#include "RecoTracker/LST/interface/LSTTrackCandidate.h"

class LSTDNNTrackCandidateSelector : public edm::stream::EDProducer<> {
public:
  explicit LSTDNNTrackCandidateSelector(edm::ParameterSet const& ps)
      : tcToken_(consumes<LSTTrackCandidateCollection>(
            ps.getParameter<edm::InputTag>("trackCandidates"))),
        threshold_(ps.getParameter<double>("threshold")) {

    produces<LSTTrackCandidateCollection>();
  }

  void produce(edm::Event& event,
               edm::EventSetup const&) override {

    // ------------------------------------------------------------
    // Retrieve Track Candidates (THIS WAS MISSING BEFORE ✅)
    // ------------------------------------------------------------
    auto const& tcs = event.get(tcToken_);
    const uint32_t n = tcs.size();

    // ------------------------------------------------------------
    // Allocate host SoA (solution version)
    // ------------------------------------------------------------
    std::vector<float> pt(n), eta(n), phi(n), chi2(n), dz(n), bendChi2(n);
    std::vector<uint16_t> nHits(n);
    std::vector<uint8_t> seedType(n);

    for (uint32_t i = 0; i < n; ++i) {
      pt[i]        = tcs[i].pt();
      eta[i]       = tcs[i].eta();
      phi[i]       = tcs[i].phi();
      chi2[i]      = tcs[i].chi2();
      dz[i]        = tcs[i].dz();
      bendChi2[i]  = tcs[i].bendChi2();
      nHits[i]     = tcs[i].nHits();
      seedType[i]  = tcs[i].seedType();
    }

    TCFeatureSoA features;
    features.pt        = pt.data();
    features.eta       = eta.data();
    features.phi       = phi.data();
    features.chi2      = chi2.data();
    features.dz        = dz.data();
    features.bendChi2  = bendChi2.data();
    features.nHits     = nHits.data();
    features.seedType  = seedType.data();
    features.size      = n;

    std::vector<float> scores(n, 0.f);

    // ------------------------------------------------------------
    // Alpaka execution
    // ------------------------------------------------------------
    using Acc = cms::alpakatools::Acc1D;
    using Queue = cms::alpakatools::Queue<Acc>;
    Queue queue;

    auto workDiv =
        alpaka::WorkDivMembers<alpaka::DimInt<1>, uint32_t>(
            alpaka::Vec<alpaka::DimInt<1>, uint32_t>::all(n),
            alpaka::Vec<alpaka::DimInt<1>, uint32_t>::all(256),
            alpaka::Vec<alpaka::DimInt<1>, uint32_t>::all(1));

    alpaka::exec<Acc>(
        queue,
        workDiv,
        DNNInferenceKernel{},
        features,
        scores.data());

    alpaka::wait(queue);

    // ------------------------------------------------------------
    // Apply selection and produce output
    // ------------------------------------------------------------
    auto out = std::make_unique<LSTTrackCandidateCollection>();
    out->reserve(n);

    for (uint32_t i = 0; i < n; ++i) {
      if (scores[i] > threshold_) {
        out->push_back(tcs[i]);
      }
    }

    event.put(std::move(out));
  }

private:
  edm::EDGetTokenT<LSTTrackCandidateCollection> tcToken_;
  double threshold_;
};

DEFINE_FWK_MODULE(LSTDNNTrackCandidateSelector);
