#ifndef RecoTracker_LSTCore_DNNKernel_h
#define RecoTracker_LSTCore_DNNKernel_h

#include <alpaka/alpaka.hpp>
#include <cmath>

#include "TCFeatureSoA.h"
#include "DNNWeights.h"

struct DNNInferenceKernel {
  template <typename Acc>
  ALPAKA_FN_ACC void operator()(
      Acc const& acc,
      TCFeatureSoA features,
      float* scores) const {

    const auto i =
      alpaka::getIdx<alpaka::Grid, alpaka::Threads>(acc)[0];

    if (i >= features.size)
      return;

    float x[N_INPUT] = {
      features.pt[i],
      features.eta[i],
      features.phi[i],
      features.chi2[i],
      static_cast<float>(features.nHits[i]),
      features.bendChi2[i],
      static_cast<float>(features.seedType[i]),
      features.dz[i]
    };

    // Layer 1
    float h1[N_H1];
    for (int j = 0; j < N_H1; ++j) {
      float s = B1[j];
      for (int k = 0; k < N_INPUT; ++k)
        s += W1[j][k] * x[k];
      h1[j] = s > 0.f ? s : 0.f;
    }

    // Layer 2
    float h2[N_H2];
    for (int j = 0; j < N_H2; ++j) {
      float s = B2[j];
      for (int k = 0; k < N_H1; ++k)
        s += W2[j][k] * h1[k];
      h2[j] = s > 0.f ? s : 0.f;
    }

    // Output
    float out = B3[0];
    for (int k = 0; k < N_H2; ++k)
      out += W3[0][k] * h2[k];

    scores[i] = 1.f / (1.f + std::exp(-out));
  }
};

#endif
