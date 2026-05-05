#ifndef RecoTracker_LSTCore_TCFeatureSoA_h
#define RecoTracker_LSTCore_TCFeatureSoA_h

#include <cstdint>

struct TCFeatureSoA {
  float* pt;
  float* eta;
  float* phi;
  float* chi2;
  float* dz;
  float* bendChi2;
  uint16_t* nHits;
  uint8_t* seedType;
  uint32_t size;
};

#endif
