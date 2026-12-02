// PrimaryGenerator.cc : default gun = 511 keV gamma along +z. Change it with /gun/... in macros.

#include "PrimaryGenerator.hh"          // our own header

#include "G4ParticleGun.hh"             // particle gun
#include "G4ParticleTable.hh"           // look up particles by name
#include "G4ParticleDefinition.hh"      // particle definition
#include "G4ThreeVector.hh"             // 3D vector
#include "G4Event.hh"                   // event class
#include "G4SystemOfUnits.hh"           // keV, cm ...

PrimaryGenerator::PrimaryGenerator()
{
  fGun = new G4ParticleGun(1);                                              // 1 particle per event
  auto* gamma = G4ParticleTable::GetParticleTable()->FindParticle("gamma"); // find the gamma definition
  fGun->SetParticleDefinition(gamma);                                       // particle type
  fGun->SetParticleEnergy(511*keV);                                         // kinetic energy
  fGun->SetParticlePosition(G4ThreeVector(0., 0., -5*cm));                  // start 5 cm in front of the crystal
  fGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));            // shoot along +z
}

PrimaryGenerator::~PrimaryGenerator()
{
  delete fGun;                                                              // free memory
}

void PrimaryGenerator::GeneratePrimaries(G4Event* event)
{
  fGun->GeneratePrimaryVertex(event);                                       // put the particle into the event
}
