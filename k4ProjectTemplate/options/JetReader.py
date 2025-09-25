from Gaudi.Configuration import INFO
from Configurables import JetReader
from k4FWCore import ApplicationMgr, EvtDataSvc
from Configurables import PodioInput

input_file = "/afs/cern.ch/user/a/aponomar/k4hep_physics_validation/output_data/TEST_wzp6_ee_nunuH_ecm240_20250905_TAGGER.root"


podioinput = PodioInput()
podioinput.collections = [
    "VertexJets"
]
podioinput.OutputLevel = DEBUG
podioinput.filename = input_file

alg = JetReader("JetReader")
alg.InputCollection = "VertexJets"

ApplicationMgr(
    TopAlg = [podioinput, alg],
    EvtSel = 'NONE',
    EvtMax = 10,
    ExtSvc = [EvtDataSvc()]
)
