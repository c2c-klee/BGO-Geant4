// StackingAction.hh : declares the class that sees every new particle (used to count created photons).

#ifndef StackingAction_h                           // include guard
#define StackingAction_h 1

#include "G4UserStackingAction.hh"                 // Geant4 base class for stacking

class EventAction;                                 // forward declaration
class DetectorConstruction;                        // forward declaration
class G4Track;                                     // forward declaration

class StackingAction : public G4UserStackingAction
{
  public:
    StackingAction(EventAction* eventAction, const DetectorConstruction* detector); // constructor
    ~StackingAction() override = default;                                           // destructor

    G4ClassificationOfNewTrack ClassifyNewTrack(const G4Track* track) override;     // called for each new track

  private:
    EventAction* fEvent = nullptr;                      // where counters live
    const DetectorConstruction* fDetector = nullptr;    // to know which volume is the crystal
};

#endif
