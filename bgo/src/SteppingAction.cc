// SteppingAction.cc : sums energy deposited in the crystal and counts photons that enter the photodetector.

#include "SteppingAction.hh"            // our own header
#include "EventAction.hh"               // counters
#include "DetectorConstruction.hh"      // volumes

#include "G4Step.hh"                    // step class
#include "G4Track.hh"                   // track class
#include "G4StepPoint.hh"               // pre/post step points
#include "G4VProcess.hh"                // process class
#include "G4OpticalPhoton.hh"           // optical photon definition
#include "G4VPhysicalVolume.hh"         // physical volume
#include "G4LogicalVolume.hh"           // logical volume
#include "G4SystemOfUnits.hh"           // eV, ns

SteppingAction::SteppingAction(EventAction* eventAction, const DetectorConstruction* detector)
  : fEvent(eventAction), fDetector(detector)                       // store the pointers
{}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
  const G4StepPoint* pre = step->GetPreStepPoint();                // where this step started
  const G4VPhysicalVolume* preVol = pre->GetTouchableHandle()->GetVolume(); // volume of this step
  if (!preVol) return;                                             // safety check
  const G4LogicalVolume* preLV = preVol->GetLogicalVolume();       // its logical volume

  // ---- 1) energy deposited in the crystal (by electrons, etc.) ----
  if (preLV == fDetector->GetCrystalLV())
    fEvent->AddEdep(step->GetTotalEnergyDeposit());                // add this step's deposit

  // ---- 2) detected optical photons ----
  G4Track* track = step->GetTrack();                               // the particle being tracked
  if (track->GetDefinition() != G4OpticalPhoton::OpticalPhotonDefinition()) return; // only optical photons

  // A photon whose step STARTS inside the PD really entered it
  // (photons reflected at the surface never take a step inside the PD).
  if (preLV != fDetector->GetPDLV()) return;

  const G4VProcess* creator = track->GetCreatorProcess();          // process that made the photon
  if (!creator || track->GetLogicalVolumeAtVertex() != fDetector->GetCrystalLV()) {
    track->SetTrackStatus(fStopAndKill);                           // not born in BGO: just remove it
    return;
  }

  G4double lambda_nm  = 1239.84198 / (track->GetTotalEnergy()/eV); // wavelength [nm] = 1239.84 / E[eV]
  G4double tArrive    = pre->GetGlobalTime();                      // time it reached the PD
  G4double tCreate    = tArrive - pre->GetLocalTime();             // global time minus age = birth time

  const G4String& name = creator->GetProcessName();                // which process made it
  if (name == "Cerenkov") {
    fEvent->AddDetCer();                                           // count detected Cherenkov
    fEvent->RecordDetectedPhoton(0, lambda_nm, tCreate/ns, tArrive/ns); // save to CSV (type 0)
  } else if (name == "Scintillation") {
    fEvent->AddDetSci();                                           // count detected scintillation
    fEvent->RecordDetectedPhoton(1, lambda_nm, tCreate/ns, tArrive/ns); // save to CSV (type 1)
  }

  track->SetTrackStatus(fStopAndKill);                             // photon absorbed by detector: stop it
}
