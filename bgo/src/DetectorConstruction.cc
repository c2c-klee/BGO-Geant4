// DetectorConstruction.cc : materials, optical properties, geometry and wrapping.

#include "DetectorConstruction.hh"          // our own header first

#include "G4NistManager.hh"                 // database of standard elements/materials
#include "G4Material.hh"                    // material class
#include "G4MaterialPropertiesTable.hh"     // optical property tables
#include "G4Box.hh"                         // box shape
#include "G4LogicalVolume.hh"               // shape + material
#include "G4PVPlacement.hh"                 // placing a volume in its mother
#include "G4ThreeVector.hh"                 // 3D vector (positions)
#include "G4OpticalSurface.hh"              // optical surface definition
#include "G4LogicalBorderSurface.hh"        // surface between two specific volumes
#include "G4SystemOfUnits.hh"               // cm, mm, eV, MeV, ns, g/cm3 ...

#include <vector>                           // std::vector

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  auto* nist = G4NistManager::Instance();                          // get the NIST database

  // ================= BGO material =================
  auto* bgo = new G4Material("BGO", 7.13*g/cm3, 3);                // name, density, number of elements
  bgo->AddElement(nist->FindOrBuildElement("Bi"), 4);              // 4 bismuth atoms
  bgo->AddElement(nist->FindOrBuildElement("Ge"), 3);              // 3 germanium atoms
  bgo->AddElement(nist->FindOrBuildElement("O"), 12);              // 12 oxygen atoms -> Bi4Ge3O12

  // photon energies for refractive index and absorption (MUST be in increasing order)
  std::vector<G4double> energy = {1.91*eV, 2.07*eV, 2.25*eV, 2.48*eV, 2.58*eV,
                                  2.76*eV, 3.10*eV, 3.54*eV, 3.87*eV};
  std::vector<G4double> rindex = {2.12, 2.13, 2.14, 2.15, 2.16,
                                  2.18, 2.22, 2.35, 2.50};         // refractive index (approximate)
  std::vector<G4double> absLength = {50*cm, 50*cm, 50*cm, 50*cm, 50*cm,
                                     40*cm, 20*cm, 2*cm, 0.2*cm};  // absorption length (placeholder)

  // scintillation emission spectrum (relative intensity, peak at 2.58 eV = 480 nm)
  std::vector<G4double> scintEnergy = {2.00*eV, 2.20*eV, 2.40*eV, 2.50*eV, 2.58*eV,
                                       2.70*eV, 2.80*eV, 3.00*eV, 3.20*eV};
  std::vector<G4double> scintSpectrum = {0.05, 0.30, 0.80, 0.95, 1.00,
                                         0.85, 0.50, 0.15, 0.02};

  auto* bgoMPT = new G4MaterialPropertiesTable();                   // container for BGO optical properties
  bgoMPT->AddProperty("RINDEX", energy, rindex);                    // refractive index (required for Cherenkov)
  bgoMPT->AddProperty("ABSLENGTH", energy, absLength);              // bulk absorption length
  bgoMPT->AddProperty("SCINTILLATIONCOMPONENT1", scintEnergy, scintSpectrum); // emission spectrum shape
  bgoMPT->AddConstProperty("SCINTILLATIONYIELD", 8500./MeV);        // photons per MeV deposited
  bgoMPT->AddConstProperty("RESOLUTIONSCALE", 1.0);                 // 1 = Poisson fluctuation
  bgoMPT->AddConstProperty("SCINTILLATIONTIMECONSTANT1", 300.*ns);  // decay time 300 ns
  bgoMPT->AddConstProperty("SCINTILLATIONYIELD1", 1.0);             // 100% of light in component 1
  bgo->SetMaterialPropertiesTable(bgoMPT);                          // attach table to BGO

  // ================= Air (world) =================
  std::vector<G4double> flatEnergy = {1.90*eV, 4.00*eV};            // two points cover the whole range
  std::vector<G4double> airIndex   = {1.0, 1.0};                    // n = 1
  auto* air = nist->FindOrBuildMaterial("G4_AIR");                  // standard air
  auto* airMPT = new G4MaterialPropertiesTable();                   // optical table for air
  airMPT->AddProperty("RINDEX", flatEnergy, airIndex);              // without RINDEX photons die at the boundary
  air->SetMaterialPropertiesTable(airMPT);                          // attach to air

  // ================= Glass (photodetector window) =================
  std::vector<G4double> glassIndex = {1.5, 1.5};                    // n = 1.5
  auto* glass = nist->FindOrBuildMaterial("G4_GLASS_PLATE");        // standard glass
  auto* glassMPT = new G4MaterialPropertiesTable();                 // optical table for glass
  glassMPT->AddProperty("RINDEX", flatEnergy, glassIndex);          // refractive index of glass
  glass->SetMaterialPropertiesTable(glassMPT);                      // attach to glass

  // ================= World =================
  auto* solidWorld = new G4Box("World", 15*cm, 15*cm, 15*cm);       // half-lengths -> 30 cm cube
  auto* logicWorld = new G4LogicalVolume(solidWorld, air, "World"); // world is air
  auto* physWorld  = new G4PVPlacement(nullptr,                     // no rotation
                                       G4ThreeVector(),             // at origin
                                       logicWorld,                  // logical volume
                                       "World",                     // name
                                       nullptr,                     // no mother (it is the world)
                                       false,                       // no boolean operation
                                       0,                           // copy number
                                       true);                       // check overlaps

  // ================= BGO crystal =================
  auto* solidCrystal = new G4Box("Crystal", 1*cm, 1*cm, 1*cm);      // 2 x 2 x 2 cm crystal
  fLogicCrystal = new G4LogicalVolume(solidCrystal, bgo, "Crystal");// crystal made of BGO
  auto* physCrystal = new G4PVPlacement(nullptr, G4ThreeVector(),   // at the centre of the world
                                        fLogicCrystal, "Crystal",
                                        logicWorld, false, 0, true);// mother = world

  // ================= Photodetector window =================
  auto* solidPD = new G4Box("PD", 1*cm, 1*cm, 0.5*mm);              // 2 x 2 cm, 1 mm thick
  fLogicPD = new G4LogicalVolume(solidPD, glass, "PD");             // made of glass
  new G4PVPlacement(nullptr,
                    G4ThreeVector(0., 0., 1*cm + 0.5*mm),           // touching the crystal's +z face
                    fLogicPD, "PD", logicWorld, false, 0, true);

  // ================= Reflective wrapping (optional) =================
  // Only the Crystal -> World (air) faces are wrapped; the Crystal -> PD face stays open.
  if (fUseWrapping) {
    auto* wrap = new G4OpticalSurface("Wrap");                      // new optical surface
    wrap->SetType(dielectric_dielectric);                           // type used for painted surfaces
    wrap->SetModel(unified);                                        // UNIFIED model
    wrap->SetFinish(groundfrontpainted);                            // diffuse paint/Teflon on the crystal
    std::vector<G4double> reflectivity = {0.95, 0.95};              // 95% reflected, 5% absorbed
    auto* wrapMPT = new G4MaterialPropertiesTable();                // table for the surface
    wrapMPT->AddProperty("REFLECTIVITY", flatEnergy, reflectivity); // attach reflectivity
    wrap->SetMaterialPropertiesTable(wrapMPT);                      // attach table to surface
    new G4LogicalBorderSurface("WrapSurface", physCrystal, physWorld, wrap); // apply on Crystal -> World
  }

  return physWorld;                                                 // give the world to Geant4
}
