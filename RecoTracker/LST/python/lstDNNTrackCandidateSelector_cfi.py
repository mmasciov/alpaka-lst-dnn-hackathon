import FWCore.ParameterSet.Config as cms

lstDNNTrackCandidateSelector = cms.EDProducer(
    "LSTDNNTrackCandidateSelector",
    threshold = cms.double(0.5)
)
