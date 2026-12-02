// ActionInit.hh : declares the class that creates and registers all user actions.

#ifndef ActionInit_h                               // include guard
#define ActionInit_h 1

#include "G4VUserActionInitialization.hh"          // Geant4 base class

class DetectorConstruction;                        // forward declaration

class ActionInit : public G4VUserActionInitialization
{
  public:
    explicit ActionInit(DetectorConstruction* detector);  // needs the detector (for volume pointers)
    ~ActionInit() override = default;                     // destructor

    void Build() const override;                          // create the actions

  private:
    DetectorConstruction* fDetector = nullptr;            // pointer to geometry class
};

#endif
