// ActionInit.cc : creates every user action and hands it to Geant4.

#include "ActionInit.hh"                // our own header
#include "PrimaryGenerator.hh"          // primary particle
#include "RunAction.hh"                 // start/end of run
#include "EventAction.hh"               // counters + output
#include "StackingAction.hh"            // counts created photons
#include "SteppingAction.hh"            // counts detected photons, Edep
#include "DetectorConstruction.hh"      // geometry

ActionInit::ActionInit(DetectorConstruction* detector)
  : fDetector(detector)                                        // store the pointer
{}

void ActionInit::Build() const
{
  auto* eventAction = new EventAction();                       // made first: others need it

  SetUserAction(new PrimaryGenerator());                       // primary particle
  SetUserAction(new RunAction(eventAction));                   // run start/end
  SetUserAction(eventAction);                                  // event start/end
  SetUserAction(new StackingAction(eventAction, fDetector));   // new tracks
  SetUserAction(new SteppingAction(eventAction, fDetector));   // every step
}
