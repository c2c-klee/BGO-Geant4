// EventAction.hh : declares the class that holds the photon counters and writes the CSV output.

#ifndef EventAction_h                              // include guard
#define EventAction_h 1

#include "G4UserEventAction.hh"                    // Geant4 base class for event actions
#include "globals.hh"                              // G4int, G4double ...

#include <fstream>                                 // std::ofstream for CSV files

class G4Event;                                     // forward declaration

class EventAction : public G4UserEventAction
{
  public:
    EventAction() = default;                       // constructor
    ~EventAction() override = default;             // destructor

    void BeginOfEventAction(const G4Event* event) override; // reset counters at event start
    void EndOfEventAction(const G4Event* event) override;   // save results at event end

    void StartRun(G4int runID);                    // called by RunAction: open files, reset totals
    void EndRun();                                 // called by RunAction: print summary, close files

    void AddCer()    { ++fNCer; }                  // one Cherenkov photon created
    void AddSci()    { ++fNSci; }                  // one scintillation photon created
    void AddDetCer() { ++fNDetCer; }               // one Cherenkov photon detected
    void AddDetSci() { ++fNDetSci; }               // one scintillation photon detected
    void AddEdep(G4double e) { fEdep += e; }       // add energy deposited in the crystal

    // write one detected photon: type 0 = Cherenkov, 1 = Scintillation
    void RecordDetectedPhoton(G4int type, G4double lambda_nm, G4double tCreate_ns, G4double tArrive_ns);

  private:
    // ---- per-event counters ----
    G4int    fEventID = 0;                         // current event number
    G4int    fNCer = 0, fNSci = 0;                 // created photons
    G4int    fNDetCer = 0, fNDetSci = 0;           // detected photons
    G4double fEdep = 0.;                           // deposited energy (internal units = MeV)

    // ---- run totals (for the summary) ----
    G4int    fNEvents = 0;                         // number of events in this run
    G4double fSumEdep = 0.;                        // sum of Edep
    G4double fSumCer = 0., fSumSci = 0.;           // sum of created photons
    G4double fSumDetCer = 0., fSumDetSci = 0.;     // sum of detected photons

    // ---- output files ----
    G4bool        fWritePhotons = true;            // false = skip the (large) per-photon file
    std::ofstream fEventFile;                      // one line per event
    std::ofstream fPhotonFile;                     // one line per detected photon
};

#endif
