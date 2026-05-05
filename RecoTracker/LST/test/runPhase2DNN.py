
import FWCore.ParameterSet.Config as cms
from HeterogeneousCore.AlpakaCore.functions import chooseDevice
process=cms.Process("TEST")
chooseDevice(process,'cpu')
process.load('FWCore.MessageService.MessageLogger_cfi')
process.load('Configuration.StandardSequences.GeometryRecoDB_cff')
process.load('Configuration.StandardSequences.MagneticField_cff')
process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_cff')
from Configuration.AlCa.GlobalTag import GlobalTag
process.GlobalTag=GlobalTag(process.GlobalTag,'auto:phase2_realistic','')
process.load('RecoTracker.Configuration.TrackingPhase2_cff')
process.load('RecoTracker.LST.lstDNNTrackCandidateSelector_cfi')
process.path=cms.Path(process.trackingPhase2Task+process.lstDNNTrackCandidateSelector)
