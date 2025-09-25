#ifndef JETREADER_H
#define JETREADER_H

#include "Gaudi/Functional/Consumer.h"
#include "Gaudi/Property.h"
#include "GaudiKernel/ITHistSvc.h"
#include "edm4hep/ReconstructedParticleCollection.h"
#include "TH1F.h"

class JetReader : public Gaudi::Functional::Consumer<void(const edm4hep::ReconstructedParticleCollection&)> {
public:
  JetReader(const std::string& name, ISvcLocator* svcLoc);

  StatusCode initialize() override;

  void operator()(const edm4hep::ReconstructedParticleCollection& jets) const override;

private:
  mutable TH1F* m_jetPtHist = nullptr;
  mutable TH1F* m_dijetMassHist = nullptr;

  Gaudi::Property<float> m_minJetPt{this, "MinJetPt", 10.0, "Minimum pT for jets to be considered"};
};

#endif
