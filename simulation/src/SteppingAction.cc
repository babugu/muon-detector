//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
//
/// \file SteppingAction.cc
/// \brief Implementation of the B1::SteppingAction class

#include "SteppingAction.hh"
#include "EventAction.hh"
#include "DetectorConstruction.hh"
#include "G4AnalysisManager.hh"
#include "G4Step.hh"
#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4LogicalVolume.hh"
#include "G4EmCalculator.hh"
#include "globals.hh"
#include "G4SIunits.hh"


namespace B1 {

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    SteppingAction::SteppingAction(EventAction *eventAction)
            : fEventAction(eventAction) {}
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    SteppingAction::~SteppingAction() {}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    void SteppingAction::UserSteppingAction(const G4Step *step) {
        if (!fScoringVolume) {
            const DetectorConstruction *detConstruction
                    = static_cast<const DetectorConstruction *>
                    (G4RunManager::GetRunManager()->GetUserDetectorConstruction());
            fScoringVolume = detConstruction->GetScoringVolume();
        }
        if (!fGeomBoundary) {
            const DetectorConstruction *detConstruction
                    = static_cast<const DetectorConstruction *>
                    (G4RunManager::GetRunManager()->GetUserDetectorConstruction());
            fGeomBoundary = detConstruction->GetDetVolume();
        }

        // get volume of the current step
        G4LogicalVolume *volume
                = step->GetPreStepPoint()->GetTouchableHandle()
                        ->GetVolume()->GetLogicalVolume();
        /*G4LogicalVolume* volume1=step->GetPostStepPoint()->GetTouchableHandle()
                ->GetVolume()->GetLogicalVolume();*/

        // check if we are in scoring volume
        /*if (volume != fScoringVolume) return;*/



        // collect energy deposited in this step


        edepStep = step->GetTotalEnergyDeposit();
        /*if (volume == fGeomBoundary && status==0) {status=1;
            Sfenergy = step->GetTrack()->GetDynamicParticle()->GetKineticEnergy();}*/
        /*if (energy < 3.2e-10  && energy > 1.6e-6) {
            Sfenergy = step->GetTrack()->GetDynamicParticle()->GetKineticEnergy();
            G4double xstep = step->GetPreStepPoint()->GetPosition().x();
            G4double ystep = step->GetPreStepPoint()->GetPosition().y();
            cal = cal + 1;
        }

}
*/
        /*G4double energy = step->GetTrack()->GetDynamicParticle()->GetKineticEnergy();
        if(energy<3.2*eV)
        {
            G4LogicalVolume* detvolume
                    = step->GetPreStepPoint()->GetTouchableHandle()
                            ->GetVolume()->GetLogicalVolume();
            if(detvolume==fGeomBoundary)
            {
                G4double energy=step->GetTrack()->GetDynamicParticle()->GetKineticEnergy();
                G4double xstep=step->GetPreStepPoint()->GetPosition().x();
                G4double ystep=step->GetPreStepPoint()->GetPosition().y();
                cal=cal+1;
            }

        }*/
        auto analysisManager = G4AnalysisManager::Instance();
        G4StepPoint *prePoint = step->GetPreStepPoint();
        G4StepPoint *endPoint = step->GetPostStepPoint();
        G4String nowvolumename = prePoint->GetTouchableHandle()->GetVolume()->GetName();
        G4Track *aTrack = step->GetTrack();
        StepID=aTrack->GetCurrentStepNumber();
        if(StepID==1)
        {
           /* G4cout
                    << G4endl
                    << "!!!!!!!!!!!!now stepID is 1!!!!!!!!!!"
                    << G4endl;*/
            ParticalName=aTrack->GetDefinition()->GetParticleName();
            if(ParticalName=="opticalphoton")
            {
                /*G4cout
                        << G4endl
                        << "!!!!!!!!!!!!get opticalphoton!!!!!!!!!!"
                        << G4endl;*/
                fEventAction->GeneratePhoton(1);
            }

        }
        G4VPhysicalVolume *nextpv = aTrack->GetNextVolume();
        if (nextpv != NULL)
        {
            G4String nextvolumename = nextpv->GetName();
                if(nowvolumename=="PhotonDet"&& nextvolumename=="World")
            {
                ParticalName=aTrack->GetDefinition()->GetParticleName();
                if(ParticalName=="opticalphoton")
                {
                    Sfenergy = aTrack->GetKineticEnergy();
                        fEventAction->EnergyandPhotonnumber(Sfenergy);
                    analysisManager->FillH1(1,Sfenergy);

                    /*G4cout
                            << G4endl
                            << "!!!!!!!!!!!!energy is!!!!!!!!!!" << Sfenergy
                            << G4endl;*/
                }
            }
        }


            fEventAction->AddEdep(edepStep);  //传递给EventAction的fEdep


//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

        }
    }

