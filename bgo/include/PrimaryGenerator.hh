#ifndef PrimaryGenerator_h                          // include guard
#define PrimaryGenerator_h 1

#include "G4VUserPrimaryGeneratorAction.hh"         // Geant4 base class for primaries

class G4ParticleGun;                                // forward declaration
class G4Event;                                      // forward declaration

class PrimaryGenerator : public G4VUserPrimaryGeneratorAction
{
  public:
    PrimaryGenerator();                             // constructor: sets up the gun
    ~PrimaryGenerator() override;                   // destructor: deletes the gun

    void GeneratePrimaries(G4Event* event) override; // called at the start of every event

  private:
    G4ParticleGun* fGun = nullptr;                  // the particle gun
};

#endif

