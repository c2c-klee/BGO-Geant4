// RunAction.cc : opens output files at run start, prints summary and closes them at run end.

#include "RunAction.hh"                 // our own header
#include "EventAction.hh"               // we call its StartRun / EndRun

#include "G4Run.hh"                     // run class

RunAction::RunAction(EventAction* eventAction)
  : fEvent(eventAction)                                 // store the pointer
{}

void RunAction::BeginOfRunAction(const G4Run* run)
{
  fEvent->StartRun(run->GetRunID());                    // open bgo_events_runN.csv etc.
}

void RunAction::EndOfRunAction(const G4Run*)
{
  fEvent->EndRun();                                     // print summary, close files
}
