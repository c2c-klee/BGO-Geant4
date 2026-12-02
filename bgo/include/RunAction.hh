// RunAction.hh : declares the class called at the start and end of each run (/run/beamOn).

#ifndef RunAction_h                                // include guard
#define RunAction_h 1

#include "G4UserRunAction.hh"                      // Geant4 base class for run actions

class G4Run;                                       // forward declaration
class EventAction;                                 // forward declaration

class RunAction : public G4UserRunAction
{
  public:
    explicit RunAction(EventAction* eventAction);  // needs the EventAction to open/close its files
    ~RunAction() override = default;               // destructor

    void BeginOfRunAction(const G4Run* run) override; // start of /run/beamOn
    void EndOfRunAction(const G4Run* run) override;   // end of /run/beamOn

  private:
    EventAction* fEvent = nullptr;                 // pointer to the event action
};

#endif
