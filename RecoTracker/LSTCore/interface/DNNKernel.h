#ifndef RecoTracker_LSTCore_DNNKernel_h
#define RecoTracker_LSTCore_DNNKernel_h
#include <alpaka/alpaka.hpp>
#include "TCFeatureSoA.h"
#include "DNNWeights.h"
struct DNNInferenceKernel {
 template<typename Acc>
 ALPAKA_FN_ACC void operator()(Acc const& acc, TCFeatureSoA feats, float* scores) const{
  auto i = alpaka::getIdx<alpaka::Grid, alpaka::Threads>(acc)[0];
  if(i>=feats.size) return; scores[i]=1.f; }
};
#endif
