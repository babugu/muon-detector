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
/// \file DetectorConstruction.hh
/// \brief Definition of the B1::DetectorConstruction class

#ifndef B1DetectorConstruction_h
#define B1DetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "globals.hh"

class G4VPhysicalVolume;
class G4LogicalVolume;
class G4MaterialPropertiesTable;
class G4Material;
class G4Element;


/// Detector construction class to define materials and geometry.

namespace B1
{

class DetectorConstruction : public G4VUserDetectorConstruction
{
  public:
    DetectorConstruction();
    ~DetectorConstruction() override;

    G4VPhysicalVolume* Construct() override;

    G4LogicalVolume* GetScoringVolume() const { return fScoringVolume; }
    G4LogicalVolume* GetDetVolume() const {return fGeomBoundary;}

  protected:
    G4LogicalVolume* fScoringVolume = nullptr;
    G4LogicalVolume* fGeomBoundary = nullptr;
private:
    G4Element* fH;
    G4Element* fC;
    G4Element* fN;
    G4Element* fO;
    G4Element* Si;
    G4Element* fGe;
    G4Element* fPb;
    G4Element* fBi;
    G4Element* fLa;
    G4Element* fLu;
    G4Element* fBr;
    G4Element* fY;
    G4Element* fSi;
    G4Element* fBa;
    G4Element* fS;
    G4Material* fLaBr3;
    G4Material* fBGO;
    G4Material* fLYSO;
    G4Material* fBaSO4;
    G4Material* fAir;
    G4Material* fvacuum;
    G4Material* fLXe;
    void DefineMaterials();
    G4MaterialPropertiesTable* MPT;
    G4MaterialPropertiesTable* RefMPT;
    G4MaterialPropertiesTable* WorldMPT;
    G4MaterialPropertiesTable* fLXe_mt;
};

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif
