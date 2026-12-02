// SteppingAction.hh : declares the class called after every step (energy deposit + detected photons).

#ifndef SteppingAction_h                           // include guard
#define SteppingAction_h 1

#include "G4UserSteppingAction.hh"                 // Geant4 base class for stepping

class EventAction;                                 // forward declaration
class DetectorConstruction;                        // forward declaration
class G4Step;                                      // forward declaration

class SteppingAction : public G4UserSteppingAction
{
  public:
    SteppingAction(EventAction* eventAction, const DetectorConstruction* detector); // constructor
    ~SteppingAction() override = default;                                           // destructor

    void UserSteppingAction(const G4Step* step) override;   // called after every step

  private:
    EventAction* fEvent = nullptr;                          // where counters live
    const DetectorConstruction* fDetector = nullptr;        // to get crystal / PD volumes
};

#endif
