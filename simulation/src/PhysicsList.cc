//
// Created by geant4 on 2022/4/6.
//
#include "PhysicsList.hh"
#include "globals.hh"
#include "G4SystemOfUnits.hh"

#include "G4EmStandardPhysics.hh"
#include "G4OpticalPhysics.hh"

PhysicsList::PhysicsList(G4int ver, const G4String&)
{
    if(ver > 0)
        G4cout << "<<< Reference Physics List QBBC " <<G4endl;

    defaultCutValue = 0.1*mm;
    SetVerboseLevel(ver);
    //EM
    RegisterPhysics(new G4EmStandardPhysics());
    //Optical
    G4OpticalPhysics* opticalPhysics=new G4OpticalPhysics();
    RegisterPhysics(opticalPhysics);
}

