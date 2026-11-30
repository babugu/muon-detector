//
// Created by geant4 on 2022/4/6.
//

#ifndef B1_PHYSICSLIST_HH
#define B1_PHYSICSLIST_HH

#include "globals.hh"
#include "G4VModularPhysicsList.hh"

class PhysicsList: public G4VModularPhysicsList
{
public:
explicit PhysicsList(G4int ver = 1, const G4String& type = "PhysicsList");
virtual ~PhysicsList()=default;

// copy constructor and hide assignment operator
PhysicsList(const PhysicsList &)=delete;
PhysicsList & operator=(const PhysicsList &right)=delete;
};

#endif //B1_PHYSICSLIST_HH
