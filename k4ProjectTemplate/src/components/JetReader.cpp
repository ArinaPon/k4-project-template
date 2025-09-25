#include "JetReader.h"
#include "GaudiKernel/MsgStream.h"
#include "GaudiKernel/ServiceHandle.h"
#include "TLorentzVector.h"

JetReader::JetReader(const std::string& name, ISvcLocator* svcLoc)
  : Consumer(name, svcLoc,
             KeyValue("input", "RefinedVertexJets")) {}

StatusCode JetReader::initialize() {
  ServiceHandle<ITHistSvc> histSvc("THistSvc", name());
  if (!histSvc) {
    error() << "Failed to retrieve THistSvc" << endmsg;
    return StatusCode::FAILURE;
  }

  m_jetPtHist = new TH1F("JetPt", "Jet p_{T};p_{T} [GeV];Entries", 100, 0.0, 200.0);
  m_dijetMassHist = new TH1F("DijetMass", "Dijet mass;M_{jj} [GeV];Entries", 100, 0.0, 500.0);

  histSvc->regHist("/rec/jets/JetPt", m_jetPtHist).ignore();
  histSvc->regHist("/rec/jets/DijetMass", m_dijetMassHist).ignore();

  return StatusCode::SUCCESS;
}

void JetReader::operator()(const edm4hep::ReconstructedParticleCollection& jets) const {
  info() << "Found " << jets.size() << " jets in event." << endmsg;

  std::vector<TLorentzVector> selectedJets;

  for (const auto& jet : jets) {
    float px = jet.getMomentum().x;
    float py = jet.getMomentum().y;
    float pT = std::sqrt(px * px + py * py);
    if (pT < m_minJetPt) continue;

    selectedJets.emplace_back(px, py, jet.getMomentum().z, jet.getEnergy());
    if (m_jetPtHist) m_jetPtHist->Fill(pT);
  }

  if (selectedJets.size() >= 2 && m_dijetMassHist) {
    TLorentzVector dijet = selectedJets[0] + selectedJets[1];
    m_dijetMassHist->Fill(dijet.M());
    info() << "Dijet invariant mass: " << dijet.M() << endmsg;
  }

}


DECLARE_COMPONENT(JetReader)
