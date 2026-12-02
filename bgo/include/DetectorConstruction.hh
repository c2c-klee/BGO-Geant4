// DetectorConstruction.hh : declares the class that builds materials and geometry.

#ifndef DetectorConstruction_h                    // include guard: skip if already loaded
#define DetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"         // Geant4 base class for geometry
#include "globals.hh"                             // G4bool, G4double, G4cout ...

class G4LogicalVolume;                            // forward declaration (only pointers are used here)
class G4VPhysicalVolume;                          // forward declaration

class DetectorConstruction : public G4VUserDetectorConstruction   // inherits from Geant4's base class
{
  public:
    DetectorConstruction() = default;                             // constructor
    ~DetectorConstruction() override = default;                   // destructor

    G4VPhysicalVolume* Construct() override;                      // Geant4 calls this to build the world

    G4LogicalVolume* GetCrystalLV() const { return fLogicCrystal; } // give other classes the crystal volume
    G4LogicalVolume* GetPDLV() const { return fLogicPD; }           // give other classes the photodetector volume

  private:
    G4LogicalVolume* fLogicCrystal = nullptr;     // BGO crystal logical volume (set in Construct)
    G4LogicalVolume* fLogicPD = nullptr;          // photodetector logical volume (set in Construct)
    G4bool fUseWrapping = true;                   // true = reflective (Teflon-like) wrap on crystal faces
};

#endif
