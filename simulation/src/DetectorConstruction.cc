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
/// \file DetectorConstruction.cc
/// \brief Implementation of the B1::DetectorConstruction class

#include "DetectorConstruction.hh"
#include "globals.hh"
#include "G4RunManager.hh"
#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4Cons.hh"
#include "G4Orb.hh"
#include "G4Sphere.hh"
#include "G4Trd.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4Tubs.hh"
#include "G4BooleanSolid.hh"
#include "G4SubtractionSolid.hh"

#include "G4LogicalBorderSurface.hh"
#include "G4LogicalSkinSurface.hh"
#include "G4OpticalSurface.hh"
#include "G4MaterialPropertiesTable.hh"

#include "G4Isotope.hh"
#include "G4Element.hh"
#include "G4Material.hh"
#include "G4UnitsTable.hh"
#include "G4PhysicalConstants.hh"


namespace B1 {

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    DetectorConstruction::DetectorConstruction() {}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    DetectorConstruction::~DetectorConstruction() {}



   /* void DetectorConstruction::DefineMaterials()
    {
        //材料定义LaBr3
        const G4int nEntries = 2;
        G4double PhotonEnergy[nEntries] = {1.0 * eV, 7.0 * eV};
//   //晶体设置
        G4double LaBr3RefractionIndex[nEntries] = {1.9, 1.9};
        G4double LaBr3AbsorptionLength[nEntries] = {50 * cm, 50 * cm};
        G4double ScintFast[nEntries] = {1.0, 1.0};
        G4double z,a;
     //定义元素
        fH= new G4Element("Hydrogen" ,"H" , z= 1., a=   1.01*g/mole);
        fC  = new G4Element("Carbon"   ,"C" , z= 6., a=  12.01*g/mole);
        fN  = new G4Element("Nitrogen" ,"N" , z= 7., a=  14.01*g/mole);
        fO  = new G4Element("Oxygen"   ,"O" , z= 8., a=  16.00*g/mole);
        fGe = new G4Element("Germanium","Ge", z=32., a=  72.59*g/mole);
        fPb = new G4Element("Lead"     ,"Pb", z=82., a= 207.19*g/mole);
        fBi = new G4Element("Bismuth"  ,"Bi", z=83., a= 208.98*g/mole);
     //定义材料
        G4double density;
        G4int ncomponents, natoms;
        G4double fractionmass;
        fBGO =new G4Material("BGO", density= 7.10*g/cm3, ncomponents=3);
        fBGO->AddElement(fO , natoms=12);
        fBGO->AddElement(fGe, natoms= 3);
        fBGO->AddElement(fBi, natoms= 4);



        MPT = new G4MaterialPropertiesTable();
    MPT->AddProperty("RINDEX",PhotonEnergy,LaBr3RefractionIndex,nEntries);
    MPT->AddProperty("ABSLENGTH",PhotonEnergy,LaBr3AbsorptionLength,nEntries);
    MPT->AddProperty("FASTCOMPONENT",PhotonEnergy,ScintFast,nEntries);
    MPT->AddConstProperty("SCINTILLATIONYIELD",63./keV);   //光产额
    MPT->AddConstProperty("RESOLOUTIONSCALE",1.);          //晶体本征分辨率
    MPT->AddConstProperty("FASTTIMECONSTANT",20.*ns);      //时间常数
    MPT->AddConstProperty("YIELDRATIO",1.);                //快慢响应之比
    fBGO->SetMaterialPropertiesTable(MPT);
    }*/


//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{


    const G4int nEntries = 2;
    const G4int LYSOnEnteries=59;
    G4double PhotonEnergy[nEntries] = {1.0 * eV, 7.0 * eV};
    G4double rereflectivity[nEntries]={0.3,0.3};
//   //LYSO晶体设置
    G4double LYSORefractionIndex[nEntries] = {1.82, 1.82};
    G4double LYSOAbsorptionLength[nEntries] = {50 * cm, 50* cm};
    G4double ScintFast[nEntries] = {1.0, 1.0};
    //BGO晶体设置
    G4double BGORefractionIndex[nEntries]={2.15,2.15};
    G4double BGOAbsorptionLength[nEntries]={}  ;
    G4double z,a;
    //BaSO4
    G4double  BaSO4RefractionIndex[2]={1.64,1.64};
    //Air
    G4double AirRefractionIndex[nEntries]={1.0,1.0};
    //定义元素
    fH= new G4Element("Hydrogen" ,"H" , z= 1., a=   1.01*g/mole);
    fC  = new G4Element("Carbon"   ,"C" , z= 6., a=  12.01*g/mole);
    fN  = new G4Element("Nitrogen" ,"N" , z= 7., a=  14.01*g/mole);
    fO  = new G4Element("Oxygen"   ,"O" , z= 8., a=  16.00*g/mole);
    fSi = new G4Element("Silicon","Si",14,28.085*g/mole);
    fS = new G4Element("Sulfur","S",16,32.065*g/mole);
    fGe = new G4Element("Germanium","Ge", z=32., a=  72.59*g/mole);
    fBr = new G4Element("Bromine","Br",35,79.904*g/mole);
    fY  = new G4Element("Yttrium","Y",39,88.905*g/mole);
    fBa = new G4Element("Barium","Ba",56,137.327*g/mole);
    fLa = new G4Element("Lanthanum", "La", 57, 138.905*g/mole);
    fLu = new G4Element("Lutetium","Lu",71,174.967*g/mole);
    fPb = new G4Element("Lead"     ,"Pb", z=82., a= 207.19*g/mole);
    fBi = new G4Element("Bismuth"  ,"Bi", z=83., a= 208.98*g/mole);


    //定义材料
    G4double density;
    G4int ncomponents, natoms;
    G4double fractionmass;
    //BGO LaBr3
    fBGO =new G4Material("BGO", density= 7.10*g/cm3, ncomponents=3);
    fBGO->AddElement(fO , natoms=12);
    fBGO->AddElement(fGe, natoms= 3);
    fBGO->AddElement(fBi, natoms= 4);
    fLaBr3 = new G4Material("LaBr3",density=5.06*g/mole,ncomponents=2);
    fLaBr3->AddElement(fLa,natoms=1);
    fLaBr3->AddElement(fBr,natoms=3);
    //LYSO
    fLYSO=new G4Material("LYSO",density=7.14*g/cm3,ncomponents=4);
    fLYSO->AddElement(fLu,71.46*perCent);
    fLYSO->AddElement(fY, 4.06*perCent);
    fLYSO->AddElement(fSi, 6.35*perCent);
    fLYSO->AddElement(fO,   18.13*perCent);
    //BaSO4
    fBaSO4=new G4Material("BaSO4",density=4.5*g/cm3,ncomponents=3);
    fBaSO4->AddElement(fBa,1);
    fBaSO4->AddElement(fS,1);
    fBaSO4->AddElement(fO,4);
    //Air
    fAir=new G4Material("[nEntries]Air",1.0*g/cm3,ncomponents=2);
    fAir->AddElement(fN,0.7);
    fAir->AddElement(fO,0.3);
    //vacuum
    fvacuum=new G4Material("vacuum",1.,1.01,density=universe_mean_density,kStateGas,0.1*kelvin,1.e-19*pascal);
    ///Liquid Xenon
    fLXe = new G4Material("LXe",z=54.,a=131.29*g/mole,density=3.020*g/cm3);
    std::vector<G4double> lxe_Energy = {7.0*eV, 7.07*eV, 7.14*eV};
    std::vector<G4double> lxe_SCINT = {0.1, 1.0, 0.1};
    std::vector<G4double> lxe_RIND = {1.59, 1.57, 1.54};
    std::vector<G4double> lxe_ABSL = {35.*cm, 35.*cm, 35.*cm};
    fLXe_mt = new G4MaterialPropertiesTable();
    fLXe_mt->AddProperty("SCINTILLATIONCOMPONENT1", lxe_Energy, lxe_SCINT);
    fLXe_mt->AddProperty("SCINTILLATIONCOMPONENT2", lxe_Energy, lxe_SCINT);
    fLXe_mt->AddProperty("RINDEX", lxe_Energy, lxe_RIND);
    fLXe_mt->AddProperty("ABSLENGTH", lxe_Energy, lxe_ABSL);
    fLXe_mt->AddConstProperty("SCINTILLATIONYIELD", 12000./MeV);
    fLXe_mt->AddConstProperty("RESOLUTIONSCALE", 1.0);
    fLXe_mt->AddConstProperty("SCINTILLATIONTIMECONSTANT1", 20.*ns);
    fLXe_mt->AddConstProperty("SCINTILLATIONTIMECONSTANT2", 45.*ns);
    fLXe_mt->AddConstProperty("SCINTILLATIONYIELD1", 1.0);
    fLXe_mt->AddConstProperty("SCINTILLATIONYIELD2", 0.0);
    fLXe->SetMaterialPropertiesTable(fLXe_mt);



    G4double photonEnergy[LYSOnEnteries] =
            { 1.79*eV, 1.82*eV, 1.85*eV, 1.88*eV, 1.91*eV, 1.94*eV, 1.97*eV, 2.00*eV, 2.03*eV, 2.06*eV,
              2.09*eV, 2.12*eV, 2.15*eV, 2.18*eV, 2.21*eV, 2.24*eV, 2.27*eV, 2.30*eV, 2.33*eV, 2.36*eV,
              2.39*eV, 2.42*eV, 2.45*eV, 2.48*eV, 2.51*eV, 2.54*eV, 2.57*eV, 2.60*eV, 2.63*eV, 2.66*eV,
              2.69*eV, 2.72*eV, 2.75*eV, 2.78*eV, 2.81*eV, 2.84*eV, 2.87*eV, 2.90*eV, 2.93*eV, 2.96*eV,
              2.99*eV, 3.02*eV, 3.05*eV, 3.08*eV, 3.11*eV, 3.14*eV, 3.17*eV, 3.20*eV, 3.23*eV, 3.26*eV,
              3.29*eV, 3.32*eV, 3.35*eV, 3.38*eV, 3.41*eV, 3.44*eV, 3.47*eV, 3.50*eV, 3.53*eV };
    /*std::vector<G4double> scintilFastLYSO =
            { 0.0      , 0.0      , 0.0      , 0.0      , 0.0      , 0.0      , 0.0      , 0.0      , 0.0002663, 0.0007171,
              0.0009977, 0.0012874, 0.0017758, 0.0024410, 0.0033048, 0.0042259, 0.0052664, 0.0065863, 0.0081868, 0.0099548,
              0.0117670, 0.0137533, 0.0160020, 0.0184767, 0.0213438, 0.0244369, 0.0272779, 0.0300683, 0.0330523, 0.0361324,
              0.0392281, 0.0426966, 0.0466133, 0.0499350, 0.0524423, 0.0541401, 0.0549326, 0.0546897, 0.0530061, 0.0502364,
              0.0457962, 0.0397516, 0.0341370, 0.0289602, 0.0234561, 0.0180727, 0.0127673, 0.0085518, 0.0058911, 0.0036205,
              0.0020551, 0.0012653, 0.0004340, 0.0      , 0.0      , 0.0      , 0.0      , 0.0      , 0.0 };*/
    G4double scintilFastLYSO[LYSOnEnteries] =
            { 0.0      , 0.0      , 0.0      , 0.0      , 0.0      , 0.0      , 0.0      , 0.0      , 0.0002663, 0.0007171,
              0.0009977, 0.0012874, 0.0017758, 0.0024410, 0.0033048, 0.0042259, 0.0052664, 0.0065863, 0.0081868, 0.0099548,
              0.0117670, 0.0137533, 0.0160020, 0.0184767, 0.0213438, 0.0244369, 0.0272779, 0.0300683, 0.0330523, 0.0361324,
              0.0392281, 0.0426966, 0.0466133, 0.0499350, 0.0524423, 0.0541401, 0.0549326, 0.0546897, 0.0530061, 0.0502364,
              0.0457962, 0.0397516, 0.0341370, 0.0289602, 0.0234561, 0.0180727, 0.0127673, 0.0085518, 0.0058911, 0.0036205,
              0.0020551, 0.0012653, 0.0004340, 0.0      , 0.0      , 0.0      , 0.0      , 0.0      , 0.0 };
    G4double refractiveIndexLYSO_SG[LYSOnEnteries] =
            { 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81,
              1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81,
              1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81,
              1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81,
              1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81,
              1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81, 1.81 };
    G4double absLYSO_SG[LYSOnEnteries] =
            { 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm,13.8*cm,
              13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm,13.8*cm,
              13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm,13.8*cm,
              13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm,13.8*cm,
              13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm,13.8*cm,
              13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm, 13.8*cm,13.8*cm };
    MPT = new G4MaterialPropertiesTable();
    /*MPT->AddProperty("RINDEX",photonEnergy, refractiveIndexLYSO_SG,LYSOnEnteries);
    MPT->AddProperty("ABSLENGTH",photonEnergy,absLYSO_SG,LYSOnEnteries);
    MPT->AddProperty("SCINTILLATIONCOMPONENT1",photonEnergy,scintilFastLYSO,LYSOnEnteries);*/
    MPT->AddProperty("RINDEX",photonEnergy,refractiveIndexLYSO_SG,LYSOnEnteries);
    MPT->AddProperty("ABSLENGTH",photonEnergy,absLYSO_SG,LYSOnEnteries);
    MPT->AddProperty("SCINTILLATIONCOMPONENT1",photonEnergy,scintilFastLYSO,LYSOnEnteries);
    MPT->AddConstProperty("SCINTILLATIONYIELD",30000./MeV);   //光产额
    MPT->AddConstProperty("RESOLUTIONSCALE",1.0);          //晶体本征分辨率
    MPT->AddConstProperty("SCINTILLATIONTIMECONSTANT1",40.*ns);      //时间常数
  /*  MPT->AddConstProperty("SCINTILLATIONTIMECONSTANT2",20*ns);*/
    /*MPT->AddConstProperty("SCINTILLATIONYIELD1",1.0);*/
 /*   MPT->AddConstProperty("SCINTILLATIONYIELD2",0.0);*/
    fLYSO->SetMaterialPropertiesTable(MPT);

    //BaSO4
    G4double effi_Ref[LYSOnEnteries]=
            {  0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
               0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
               0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
               0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
               0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
               0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
            };
    /*1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,*/
    G4double refl_Ref[LYSOnEnteries]=
            {  1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
               1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
               1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
               1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
               1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
                    /*0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8,*/
               1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0
            };
    G4double RindexBaSO4[LYSOnEnteries]=
            { 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64,
              1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64,
              1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64,
              1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64,
              1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64,
              1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64, 1.64
            };
    RefMPT = new G4MaterialPropertiesTable();
    RefMPT->AddProperty("RINDEX",photonEnergy,RindexBaSO4,LYSOnEnteries);
    RefMPT->AddProperty("REFLECTIVITY",photonEnergy,refl_Ref,LYSOnEnteries);
    RefMPT->AddProperty("EFFICIENCY",photonEnergy,effi_Ref,LYSOnEnteries);
    fBaSO4->SetMaterialPropertiesTable(RefMPT);
    //真空
    G4double RindexVacuum[LYSOnEnteries]=
            {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
             1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
             1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
             1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
             1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
             1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0
            };
    WorldMPT = new G4MaterialPropertiesTable();
    WorldMPT->AddProperty("RINDEX",photonEnergy,RindexVacuum,LYSOnEnteries);
    fvacuum->SetMaterialPropertiesTable(WorldMPT);
  // Get nist material manager
  G4NistManager* nist = G4NistManager::Instance();

  // Envelope parameters
  //
  G4double env_sizeXY = 4*mm, env_sizeZ = 20*mm;
  /*G4Material* env_mat = nist->FindOrBuildMaterial("LaBr3");*/

  // Option to switch on/off checking of volumes overlaps
  //
  G4bool checkOverlaps = true;

  //几何体构建------------------------------------------------------------------------------------------------------------
  //--------------------------------------------------------------------------------------------------------------------
  // World
  G4double world_sizeXY = 12*env_sizeXY;
  G4double world_sizeZ  = 12*env_sizeZ;
  G4Material* world_mat = fvacuum;

  G4Box* solidWorld =
    new G4Box("World",                       //its name
       0.5*world_sizeXY, 0.5*world_sizeXY, 0.5*world_sizeZ);     //its size

  G4LogicalVolume* logicWorld =
    new G4LogicalVolume(solidWorld,          //its solid
                        world_mat,           //its material
                        "World");            //its name

  G4VPhysicalVolume* physWorld =
    new G4PVPlacement(0,                     //no rotation
                      G4ThreeVector(),       //at (0,0,0)
                      logicWorld,            //its logical volume
                      "World",               //its name
                      0,                     //its mother  volume
                      false,                 //no boolean operation
                      0,                     //copy number
                      checkOverlaps);        //overlaps checking

  //
  // Envelope
  G4Material* env_mat = fLYSO;
  /*G4Material* env_mat=nist->FindOrBuildMaterial("G4_BGO");*/
  G4Box* solidEnv =
    new G4Box("Envelope",                    //its name
        0.5*env_sizeXY, 0.5*env_sizeXY, 0.5*env_sizeZ); //its size

  G4LogicalVolume* logicEnv =
    new G4LogicalVolume(solidEnv,            //its solid
                        env_mat,             //its material
                        "Envelope");         //its name

    G4VPhysicalVolume* PhyEnv=new G4PVPlacement(0,                       //no rotation
                    G4ThreeVector(),         //at (0,0,0)
                    logicEnv,                //its logical volume
                    "Envelope",              //its name
                    logicWorld,              //its mother  volume
                    false,                   //no boolean operation
                    0,                       //copy number
                    checkOverlaps);          //overlaps checking
//Tube
/*G4Material* sti_mat=nist->FindOrBuildMaterial("G4_BGO");
G4Tubs* soildStiTube=new G4Tubs("Sti",0*cm,2*cm,6*cm,0,6.28);
G4LogicalVolume* logicSti=new G4LogicalVolume(soildStiTube,sti_mat,"Tube");
G4VPhysicalVolume* PhySti=new G4PVPlacement(0,
                  G4ThreeVector(),
                  logicSti,
                  "Tube",
                  logicWorld,
                  false,
                  0,
                  checkOverlaps);*/

    //反射层
    /*G4Material* ref_mat=nist->FindOrBuildMaterial("G4_BARIUM_SULFATE");*/
    G4Material* ref_mat=fBaSO4;
    G4Box* solidEnv2=new G4Box("Env2",0.5*(env_sizeXY+3e-1*cm),0.5*(env_sizeXY+3e-1*cm),0.5*env_sizeZ);
    G4SubtractionSolid* solidRef=new G4SubtractionSolid("Ref",solidEnv2,solidEnv);
    G4LogicalVolume* logicRef=new G4LogicalVolume(solidRef,ref_mat,"Ref");
    G4VPhysicalVolume* PhyRef=new G4PVPlacement(0,G4ThreeVector(),logicRef,"Ref",logicWorld,false,0,checkOverlaps);
    G4Box* soildEnv3=new G4Box("Env3",0.5*(env_sizeXY+3e-1*cm),0.5*(env_sizeXY+3e-1*cm),0.5*3e-1*cm);
    G4LogicalVolume* logicRef1=new G4LogicalVolume(soildEnv3,ref_mat,"Ref1");
    G4VPhysicalVolume* PhyRef1=new G4PVPlacement(0,G4ThreeVector(0.,0.,-(1+1.5e-1)*cm),logicRef1,"Ref1",logicWorld,false,0,checkOverlaps);


    //真空volume用于探测
    G4Material* Photondet_mat=fvacuum;
    G4Box* solidPhotonDet=new G4Box("PhotonDet",0.5*env_sizeXY,0.5*env_sizeXY,0.5*0.05*cm);
    G4LogicalVolume* logicDet=new G4LogicalVolume(solidPhotonDet,Photondet_mat,"PhotonDet");
    G4VPhysicalVolume* PhyDet=new G4PVPlacement(0,G4ThreeVector(0.,0.,(1+0.05*0.5)*cm),logicDet,"PhotonDet",logicWorld,false,0.,checkOverlaps);


// 表面处理-----------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------
   /*G4OpticalSurface* OpSurface = new G4OpticalSurface("StiSurface");
   G4LogicalSkinSurface* Surface=new G4LogicalSkinSurface("StiSurface",logicEnv,OpSurface);
    OpSurface->SetType(dielectric_metal);
    OpSurface->SetFinish(groundlumirrorglue);
    OpSurface->SetModel(glisur); //p225
    OpSurface->SetPolish(0.8);
    G4OpticalSurface* opticalSurface = dynamic_cast<G4OpticalSurface*>(
            Surface->GetSurface(logicEnv)->GetSurfaceProperty());
    if(opticalSurface)
        opticalSurface->DumpInfo();*/
    //闪烁晶体与反射层
    G4OpticalSurface* OpRefSurface=new G4OpticalSurface("RefSurface");
    OpRefSurface->SetType(dielectric_metal);
    OpRefSurface->SetFinish(polished);
    OpRefSurface->SetModel(glisur);
    /*OpRefSurface->SetSigmaAlpha(0.2);*/
    G4LogicalBorderSurface* RefCrySurface=new G4LogicalBorderSurface("RefSurface",PhyEnv,PhyRef,OpRefSurface);
    G4MaterialPropertiesTable* RefCrySurfaceProperties=new G4MaterialPropertiesTable();
    /*G4double effi_Ref[LYSOnEnteries]=
            {  0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
               0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
               0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
               0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
               0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
               0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0
            };
    //1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    G4double refl_Ref[LYSOnEnteries]=
            {  1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
               1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
               1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
               1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
               1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
               //0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8,
               1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0
            };*/
    RefCrySurfaceProperties->AddProperty("REFLECTIVITY",photonEnergy,refl_Ref,LYSOnEnteries);
    RefCrySurfaceProperties->AddProperty("EFFICIENCY",photonEnergy,effi_Ref,LYSOnEnteries);
    OpRefSurface->SetMaterialPropertiesTable(RefCrySurfaceProperties);




    G4OpticalSurface* OpRefSurface1=new G4OpticalSurface("RefSurface1");
    OpRefSurface1->SetType(dielectric_metal);
    OpRefSurface1->SetFinish(polished);
    OpRefSurface1->SetModel(glisur);
    /*OpRefSurface1->SetSigmaAlpha(0.2);*/
    G4LogicalBorderSurface* RefCrySurface1=new G4LogicalBorderSurface("RefSurface1",PhyEnv,PhyRef1,OpRefSurface1);
    G4MaterialPropertiesTable* RefCrySurface1Properties=new G4MaterialPropertiesTable();
    RefCrySurface1Properties->AddProperty("REFLECTIVITY",photonEnergy,refl_Ref,LYSOnEnteries);
    RefCrySurface1Properties->AddProperty("EFFICIENCY",photonEnergy,effi_Ref,LYSOnEnteries);
    OpRefSurface->SetMaterialPropertiesTable(RefCrySurface1Properties);

    //闪烁晶体与探测器
    G4OpticalSurface* OpStiDetSurface=new G4OpticalSurface("StiDetSurface");
    OpStiDetSurface->SetType(dielectric_metal);
    OpStiDetSurface->SetFinish(polished);
    OpStiDetSurface->SetModel(glisur);
    /*OpStiDetSurface->SetSigmaAlpha(0.2);*/
    G4LogicalBorderSurface* StiDetSurface=new G4LogicalBorderSurface("StiDetSurface",PhyDet,PhyEnv,OpStiDetSurface);
    //反射层与World
    G4OpticalSurface* OpRefWorldSurface=new G4OpticalSurface("RefWorldSurface");
    OpRefWorldSurface->SetType(dielectric_metal);
    OpRefWorldSurface->SetFinish(polished);
    OpRefWorldSurface->SetModel(glisur);
    /*OpRefWorldSurface->SetSigmaAlpha(0.2);*/
    G4LogicalBorderSurface* RefWorldSurface= new G4LogicalBorderSurface("RefWorldSyrface",PhyDet,physWorld,OpRefWorldSurface);



  //
  // Shape 1
  //
  /*G4Material* shape1_mat = nist->FindOrBuildMaterial("G4_A-150_TISSUE");
  G4ThreeVector pos1 = G4ThreeVector(0, 2*cm, -7*cm);

  // Conical section shape
  G4double shape1_rmina =  0.*cm, shape1_rmaxa = 2.*cm;
  G4double shape1_rminb =  0.*cm, shape1_rmaxb = 4.*cm;
  G4double shape1_hz = 3.*cm;
  G4double shape1_phimin = 0.*deg, shape1_phimax = 360.*deg;
  G4Cons* solidShape1 =
    new G4Cons("Shape1",
    shape1_rmina, shape1_rmaxa, shape1_rminb, shape1_rmaxb, shape1_hz,
    shape1_phimin, shape1_phimax);

  G4LogicalVolume* logicShape1 =
    new G4LogicalVolume(solidShape1,         //its solid
                        shape1_mat,          //its material
                        "Shape1");           //its name

  new G4PVPlacement(0,                       //no rotation
                    pos1,                    //at position
                    logicShape1,             //its logical volume
                    "Shape1",                //its name
                    logicEnv,                //its mother  volume
                    false,                   //no boolean operation
                    0,                       //copy number
                    checkOverlaps);          //overlaps checking

  //
  // Shape 2
  //
  G4Material* shape2_mat = nist->FindOrBuildMaterial("G4_BONE_COMPACT_ICRU");
  G4ThreeVector pos2 = G4ThreeVector(0, -1*cm, 7*cm);

  // Trapezoid shape
  G4double shape2_dxa = 12*cm, shape2_dxb = 12*cm;
  G4double shape2_dya = 10*cm, shape2_dyb = 16*cm;
  G4double shape2_dz  = 6*cm;
  G4Trd* solidShape2 =
    new G4Trd("Shape2",                     //its name
              0.5*shape2_dxa, 0.5*shape2_dxb,
              0.5*shape2_dya, 0.5*shape2_dyb, 0.5*shape2_dz); //its size

  G4LogicalVolume* logicShape2 =
    new G4LogicalVolume(solidShape2,         //its solid
                        shape2_mat,          //its material
                        "Shape2");           //its name

  new G4PVPlacement(0,                       //no rotation
                    pos2,                    //at position
                    logicShape2,             //its logical volume
                    "Shape2",                //its name
                    logicEnv,                //its mother  volume
                    false,                   //no boolean operation
                    0,                       //copy number
                    checkOverlaps);          //overlaps checking
*/
  // Set Shape2 as scoring volume
  //
    fScoringVolume = logicEnv;
    fGeomBoundary = logicDet;

  //
  //always return the physical World
  //
  return physWorld;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}
