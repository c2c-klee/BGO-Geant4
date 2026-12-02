// EventAction.cc : resets counters, writes CSV rows, and prints the run summary.

#include "EventAction.hh"               // our own header

#include "G4Event.hh"                   // event class
#include "G4SystemOfUnits.hh"           // keV
#include "G4ios.hh"                     // G4cout

#include <string>                       // std::to_string

void EventAction::StartRun(G4int runID)
{
  fNEvents = 0;                                                     // reset run totals
  fSumEdep = fSumCer = fSumSci = fSumDetCer = fSumDetSci = 0.;

  std::string tag = std::to_string(runID);                          // run number as text, e.g. "0"
  fEventFile.open("bgo_events_run" + tag + ".csv");                 // per-event file
  fEventFile << "event,edep_keV,nCer_created,nSci_created,nCer_detected,nSci_detected\n"; // header

  if (fWritePhotons) {
    fPhotonFile.open("bgo_photons_run" + tag + ".csv");             // per-photon file
    fPhotonFile << "event,type,wavelength_nm,t_create_ns,t_arrive_ns\n"; // type: 0=Cherenkov 1=Scint
  }
}

void EventAction::BeginOfEventAction(const G4Event* event)
{
  fEventID = event->GetEventID();                                   // remember event number
  fNCer = fNSci = fNDetCer = fNDetSci = 0;                          // reset photon counters
  fEdep = 0.;                                                       // reset deposited energy
}

void EventAction::RecordDetectedPhoton(G4int type, G4double lambda_nm,
                                       G4double tCreate_ns, G4double tArrive_ns)
{
  if (!fWritePhotons || !fPhotonFile.is_open()) return;             // nothing to do if disabled
  fPhotonFile << fEventID << ',' << type << ',' << lambda_nm << ','
              << tCreate_ns << ',' << tArrive_ns << '\n';           // one CSV row
}

void EventAction::EndOfEventAction(const G4Event*)
{
  if (fEventFile.is_open()) {
    fEventFile << fEventID << ',' << fEdep/keV << ','               // write event row (Edep in keV)
               << fNCer << ',' << fNSci << ','
               << fNDetCer << ',' << fNDetSci << '\n';
  }

  ++fNEvents;                                                       // add to run totals
  fSumEdep   += fEdep;
  fSumCer    += fNCer;
  fSumSci    += fNSci;
  fSumDetCer += fNDetCer;
  fSumDetSci += fNDetSci;
}

void EventAction::EndRun()
{
  if (fNEvents > 0) {
    G4double n = fNEvents;                                          // as a double for division
    G4cout << "\n================ BGO run summary ================\n"
           << " Events                        : " << fNEvents              << "\n"
           << " Mean Edep in crystal [keV]    : " << fSumEdep/keV/n        << "\n"
           << " Mean Cherenkov photons made   : " << fSumCer/n             << "\n"
           << " Mean Scint. photons made      : " << fSumSci/n             << "\n"
           << " Mean Cherenkov detected       : " << fSumDetCer/n          << "\n"
           << " Mean Scint. detected          : " << fSumDetSci/n          << "\n"
           << "=================================================\n" << G4endl;
  }
  if (fEventFile.is_open())  fEventFile.close();                    // close files so data is saved
  if (fPhotonFile.is_open()) fPhotonFile.close();
}
