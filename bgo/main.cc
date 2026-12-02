// main.cc : entry point. Builds the run manager, physics (with optical), geometry and actions.

#include "G4RunManagerFactory.hh"     // creates the run manager (controls the whole simulation)
#include "G4UImanager.hh"             // lets code send commands like typing them in the terminal
#include "G4UIExecutive.hh"           // interactive terminal / window
#include "G4VisExecutive.hh"          // visualization manager
#include "FTFP_BERT.hh"               // standard reference physics list
#include "G4OpticalPhysics.hh"        // Cherenkov, scintillation, absorption, boundary processes
#include "G4OpticalParameters.hh"     // settings for the optical processes
#include "G4String.hh"                // Geant4 string class

#include "DetectorConstruction.hh"    // our geometry + materials
#include "ActionInit.hh"              // registers our user actions

#include "G4ScoringManager.hh"
#include "G4TScoreHistFiller.hh"
#include "G4AnalysisManager.hh"

int main(int argc, char** argv)
{
  // no macro file given -> interactive mode, otherwise batch mode
  G4UIExecutive* ui = (argc == 1) ? new G4UIExecutive(argc, argv) : nullptr;
  G4ScoringManager::GetScoringManager();                       // enable scoring
  // Serial = single thread (simplest, and our counting code assumes it)
  auto* runManager = G4RunManagerFactory::CreateRunManager(G4RunManagerType::Serial);

  auto* detector = new DetectorConstruction();            // create geometry class
  runManager->SetUserInitialization(detector);            // give it to Geant4

  auto* physics = new FTFP_BERT();                        // create standard physics list
  physics->RegisterPhysics(new G4OpticalPhysics());       // add optical physics to it
  runManager->SetUserInitialization(physics);             // give physics to Geant4

  auto* op = G4OpticalParameters::Instance();             // global optical settings
  op->SetProcessActivation("Cerenkov", true);             // Cherenkov light ON
  op->SetProcessActivation("Scintillation", true);        // scintillation light ON
  op->SetCerenkovMaxPhotonsPerStep(100);                  // max Cherenkov photons per step
  op->SetCerenkovMaxBetaChange(10.0);                     // max % change of beta in a step
  op->SetCerenkovTrackSecondariesFirst(true);             // track Cherenkov photons immediately
  op->SetScintTrackSecondariesFirst(true);                // track scintillation photons immediately

  runManager->SetUserInitialization(new ActionInit(detector)); // register user actions

  auto* visManager = new G4VisExecutive();                // visualization manager
  visManager->Initialize();                               // start it

  auto* UImanager = G4UImanager::GetUIpointer();          // command interpreter
  if (ui) {                                               // interactive mode
    UImanager->ApplyCommand("/control/execute vis.mac");  // draw geometry etc.
    ui->SessionStart();                                   // wait for user commands
    delete ui;
  } else {                                                // batch mode
    G4String command = "/control/execute ";
    UImanager->ApplyCommand(command + argv[1]);           // run the macro given on command line
  }

  delete visManager;                                      // clean up
  delete runManager;
  return 0;
}