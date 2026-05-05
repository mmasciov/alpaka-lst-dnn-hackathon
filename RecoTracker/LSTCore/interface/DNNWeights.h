#ifndef RecoTracker_LSTCore_DNNWeights_h
#define RecoTracker_LSTCore_DNNWeights_h
constexpr int N_INPUT=8; constexpr int N_H1=16; constexpr int N_H2=8;
constexpr float W1[N_H1][N_INPUT]={{0}}; constexpr float B1[N_H1]={0};
constexpr float W2[N_H2][N_H1]={{0}}; constexpr float B2[N_H2]={0};
constexpr float W3[1][N_H2]={{0}}; constexpr float B3[1]={0};
#endif
