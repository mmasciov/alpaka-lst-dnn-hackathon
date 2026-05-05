#include "FWCore/Framework/interface/stream/EDProducer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"
class LSTDNNTrackCandidateSelector: public edm::stream::EDProducer<> {
 public:
  explicit LSTDNNTrackCandidateSelector(edm::ParameterSet const&){}
  void produce(edm::Event&, edm::EventSetup const&) override{}
};
DEFINE_FWK_MODULE(LSTDNNTrackCandidateSelector);
