// StackingAction.cc : counts optical photons created in the crystal, split by Cherenkov / scintillation.

#include "StackingAction.hh"            // our own header
#include "EventAction.hh"               // counters
#include "DetectorConstruction.hh"      // crystal volume

#include "G4Track.hh"                   // track class
#include "G4VProcess.hh"                // process class (for GetProcessName)
#include "G4OpticalPhoton.hh"           // optical photon definition
#include "G4VPhysicalVolume.hh"         // physical volume

StackingAction::StackingAction(EventAction* eventAction, const DetectorConstruction* detector)
  : fEvent(eventAction), fDetector(detector)                    // store the pointers
{}

G4ClassificationOfNewTrack StackingAction::ClassifyNewTrack(const G4Track* track)
{
  if (track->GetDefinition() != G4OpticalPhoton::OpticalPhotonDefinition())
    return fUrgent;                                             // not an optical photon: track normally

  const G4VProcess* creator = track->GetCreatorProcess();       // process that made this photon
  if (!creator) return fUrgent;                                 // primary particle: no creator

  const G4VPhysicalVolume* vol = track->GetVolume();            // volume where the photon was born
  if (!vol || vol->GetLogicalVolume() != fDetector->GetCrystalLV())
    return fUrgent;                                             // count only photons born in the BGO

  const G4String& name = creator->GetProcessName();             // "Cerenkov" or "Scintillation"
  if (name == "Cerenkov")           fEvent->AddCer();           // Cherenkov photon created
  else if (name == "Scintillation") fEvent->AddSci();           // scintillation photon created

  return fUrgent;                                               // track it now
}
