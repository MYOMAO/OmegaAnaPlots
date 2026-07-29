#include "TROOT.h"
#include "TH1.h"
#include "TTree.h"
#include "TH2.h"
#include "TF1.h"
#include "TFile.h"
#include "TMath.h"
#include "TSystem.h"
#include "TVector2.h"
#include "TLorentzVector.h"
#include "TVector3.h"
#include "TRandom.h"
#include <iostream>
#include <fstream>

#include "TCanvas.h"
#include "TF1.h"
#include "TFile.h"
#include "TGraphAsymmErrors.h"
#include "TGraphErrors.h"
#include "TGraph.h"

#include "TLatex.h"
#include "TStyle.h"

#include "TLegend.h"
#include <set>

using namespace std;

using std::cout;
using std::endl;

void MissingNtuplizer(int Opt){

	TString Name;
	TString infile;
	TString Torus;

	if(Opt == 0) infile = "PiPi_Missing_Torus+1.root";
	if(Opt == 1) infile = "PiPi_Missing_Torus-1.root";	



	if(Opt == 0) Torus = "Torus+1";
	if(Opt == 1) Torus = "Torus-1";

	TFile * fin = new TFile(infile.Data());
	fin->cd();





	int PairID;
	float MissingMass;
	float TripletMass;
	int NGamma;

	int NPiM;
	int NPiP;


	float TripletPx;
	float TripletPy;
	float TripletPz;
	float TripletE;

	float MissingPx;
	float MissingPy;
	float MissingPz;
	float MissingE;
	int EvtHelicity;


	int NElec;

	float nu;

	int NP;

	float ProtonMass = 0.938;

	TLorentzVector * EBeam = new TLorentzVector;
	TLorentzVector * ProtonTarget = new TLorentzVector;


	float PiZeroMesonMass = 0.135;

	float OmegaMesonMass = 0.782;

	float ElecMass = 0.000511;
	float ElecBeamE = 10.6;

	float PiMass = 0.139;
	float PMass = 0.938;
	float PEnergy = 0;

	EBeam->SetXYZM(0,0,ElecBeamE,ElecMass);

	TVector3 ElectronBeam(0,0,ElecBeamE);


	vector<float> * ProtonPxVec = 0;
	vector<float>  * ProtonPyVec = 0;
	vector<float>  *ProtonPzVec = 0;

	vector<float> * ElectronPxVec = 0;
	vector<float>  * ElectronPyVec = 0;
	vector<float>  * ElectronPzVec = 0;


	std::vector<float> * QSquareVec = 0;
	std::vector<float> * tVec = 0;

	float PiPPx;
	float PiPPy;
	float PiPPz;

	float PiMPx;
	float PiMPy;
	float PiMPz;
	

	float PairPx;
	float PairPy;
	float PairPz;
	float PairE;
	float PairMass;

	float Gamma1Px;
	float Gamma1Py;
	float Gamma1Pz;

	float Gamma2Px;
	float Gamma2Py;
	float Gamma2Pz;
		
	TLorentzVector * Proton = new TLorentzVector;
	TLorentzVector * OldMissingVec = new TLorentzVector;



	ProtonTarget->SetXYZM(0,0,0,ProtonMass);

	TTree * MissingTree = (TTree * ) fin->Get("MissingTree");
	MissingTree->SetBranchAddress("TripletMass",&TripletMass);
	MissingTree->SetBranchAddress("EvtHelicity",&EvtHelicity);
	MissingTree->SetBranchAddress("PairID",&PairID);

	MissingTree->SetBranchAddress("PairMass",&PairMass);
	MissingTree->SetBranchAddress("PairE",&PairE);
	MissingTree->SetBranchAddress("MissingMass",&MissingMass);
	MissingTree->SetBranchAddress("tVec",&tVec);
	MissingTree->SetBranchAddress("NGamma",&NGamma);
	MissingTree->SetBranchAddress("TripletPx",&TripletPx);
	MissingTree->SetBranchAddress("TripletPy",&TripletPy);
	MissingTree->SetBranchAddress("TripletPz",&TripletPz);
	MissingTree->SetBranchAddress("TripletE",&TripletE);

	MissingTree->SetBranchAddress("MissingPx",&MissingPx);
	MissingTree->SetBranchAddress("MissingPy",&MissingPy);
	MissingTree->SetBranchAddress("MissingPz",&MissingPz);
	MissingTree->SetBranchAddress("MissingE",&MissingE);

	MissingTree->SetBranchAddress("PiPPx",&PiPPx);
	MissingTree->SetBranchAddress("PiPPy",&PiPPy);
	MissingTree->SetBranchAddress("PiPPz",&PiPPz);

	MissingTree->SetBranchAddress("PiMPx",&PiMPx);
	MissingTree->SetBranchAddress("PiMPy",&PiMPy);
	MissingTree->SetBranchAddress("PiMPz",&PiMPz);

	MissingTree->SetBranchAddress("ElectronPxVec",&ElectronPxVec);
	MissingTree->SetBranchAddress("ElectronPyVec",&ElectronPyVec);
	MissingTree->SetBranchAddress("ElectronPzVec",&ElectronPzVec);


	MissingTree->SetBranchAddress("Gamma1Px",&Gamma1Px);
	MissingTree->SetBranchAddress("Gamma1Py",&Gamma1Py);
	MissingTree->SetBranchAddress("Gamma1Pz",&Gamma1Pz);

	MissingTree->SetBranchAddress("Gamma2Px",&Gamma2Px);
	MissingTree->SetBranchAddress("Gamma2Py",&Gamma2Py);
	MissingTree->SetBranchAddress("Gamma2Pz",&Gamma2Pz);




	MissingTree->SetBranchAddress("ProtonPxVec",&ProtonPxVec);
	MissingTree->SetBranchAddress("ProtonPyVec",&ProtonPyVec);
	MissingTree->SetBranchAddress("ProtonPzVec",&ProtonPzVec);

	MissingTree->SetBranchAddress("NElec",&NElec);
	MissingTree->SetBranchAddress("NP",&NP);
	MissingTree->SetBranchAddress("NPiP",&NPiP);
	MissingTree->SetBranchAddress("NPiM",&NPiM);
	MissingTree->SetBranchAddress("NGamma",&NGamma);
	
	MissingTree->SetBranchAddress("TripletE",&TripletE);
	MissingTree->SetBranchAddress("QSquareVec",&QSquareVec);

	MissingTree->SetBranchAddress("PairPx",&PairPx);
	MissingTree->SetBranchAddress("PairPy",&PairPy);
	MissingTree->SetBranchAddress("PairPz",&PairPz);
	MissingTree->SetBranchAddress("PairE",&PairE);
	MissingTree->SetBranchAddress("PairMass",&PairMass);


	int EventID;
	float Q2;
	float t;
	float W_Hadronic;
	float W_Leptonic;

	float x;
	float Phi;
	float Phi_2;
	float Theta;	
	float PiZeroMass;	
	float OmegaMass;
	float MX2;

	int NElec2;
	int NP2;
	int NPiP2;
	int NPiM2;
	int NGamma2;
	int NPiZero;
	int NOmega;
	int Helicity;
	int NPair;

	float PiPP;
	float PiMP;
	float PiZP;
	float Gamma1E;
	float Gamma2E;

	int TorusValue = Opt;

	TFile * fout = new TFile(Form("OutFile/MissingPion_%s.root",Torus.Data()),"RECREATE");
	fout->cd();

	TTree * OmegaTree = new TTree("OmegaTree","OmegaTree");

	//Event Global Topologies
	OmegaTree->Branch("Torus",&TorusValue);

	OmegaTree->Branch("EventID",&EventID);
	OmegaTree->Branch("PairID",&NPair);	
	OmegaTree->Branch("Helicity",&Helicity);

	OmegaTree->Branch("NElec",&NElec2);
	OmegaTree->Branch("NP",&NP2);
	OmegaTree->Branch("NPiP",&NPiP2);
	OmegaTree->Branch("NPiM",&NPiM2);
	OmegaTree->Branch("NGamma",&NGamma2);
	OmegaTree->Branch("NPiZero",&NPiZero);
	OmegaTree->Branch("NOmega",&NOmega);

	//DIS Kinematics

	OmegaTree->Branch("x",&x);
	OmegaTree->Branch("Phi",&Phi);
	OmegaTree->Branch("Phi_2",&Phi_2);	
	OmegaTree->Branch("Q2",&Q2);
	OmegaTree->Branch("t",&t);
	OmegaTree->Branch("W_Leptonic",&W_Leptonic);
	OmegaTree->Branch("Theta",&Theta);

	//Masses
	OmegaTree->Branch("W_Hadronic",&W_Hadronic);
	OmegaTree->Branch("OmegaMass",&OmegaMass);
	OmegaTree->Branch("PiZeroMass",&PiZeroMass);
	OmegaTree->Branch("MX2",&MX2);

	/*//Training Info
	OmegaTree->Branch("PiPP",&PiPP);
	OmegaTree->Branch("PiMP",&PiMP);
	OmegaTree->Branch("PiZP",&PiZP);
	OmegaTree->Branch("Gamma1E",&Gamma1E);
	OmegaTree->Branch("Gamma2E",&Gamma2E);
	*/



	int NEvents = MissingTree->GetEntries();

	//NEvents = 100000;

	float MissingMass2;

	for(int i = 0; i < NEvents; i++){

		if(i%100000 == 0) cout << "Now Working on Event i = " << i << endl;

		MissingTree->GetEntry(i);

		EventID = i;
		Helicity = EvtHelicity;
		NPair = PairID;


		MissingMass2 = 999;
		Phi = 999;

		OldMissingVec->SetPxPyPzE(MissingPx,MissingPy,MissingPz,MissingE);


			
		NOmega = 0;
		NPiZero = 0;


		float ProtonFinalPx;
		float ProtonFinalPy;
		float ProtonFinalPz;

		if((NElec != 1)  || (NPiP + NPiM != 1) || (NP != 1) || ( NGamma < 2)) continue;

		Q2 = -1 * QSquareVec->at(0);
		t =  -1 * tVec->at(0);
		//TVector3 ProtonFinalVec(ProtonFinalPx,ProtonFinalPy,ProtonFinalPz);
		TLorentzVector* Electron = new TLorentzVector;

		float ProtonPx2 = ProtonPxVec->at(0);
		float ProtonPy2 = ProtonPyVec->at(0);
		float ProtonPz2 = ProtonPzVec->at(0);
		float ElectronPx = ElectronPxVec->at(0);
		float ElectronPy = ElectronPyVec->at(0);
		float ElectronPz = ElectronPzVec->at(0);

		Proton->SetXYZM(ProtonPx2,ProtonPy2,ProtonPz2,ProtonMass);
		Electron->SetXYZM(ElectronPx,ElectronPy,ElectronPz,ElecMass);

		TLorentzVector * PionMissVec = new TLorentzVector;

		TLorentzVector * PiZero = new TLorentzVector;

		PiZero->SetPxPyPzE(PairPx,PairPy,PairPz,PairE);


		PiZeroMass = PairMass;

		if(PairMass > 0.11 && PairMass < 0.16){
			PiZero->SetXYZM(PairPx,PairPy,PairPz,PiZeroMesonMass);
			NPiZero++;
		}

		TLorentzVector * Pion = new TLorentzVector;

		if(NPiP == 1){

			Pion->SetXYZM(PiPPx,PiPPy,PiPPz,PiMass);
			//*PionMissVec  = *EBeam + *ProtonTarget - *Proton - *Electron - *PiZero - *Pion;

		}
		if(NPiM == 1){

			Pion->SetXYZM(PiMPx,PiMPy,PiMPz,PiMass);


		}
		
		*PionMissVec  = *EBeam + *ProtonTarget - *Proton - *Electron - *PiZero - *Pion;
		
		MissingMass2 = PionMissVec->M2();

	
		TLorentzVector * NewPion = new TLorentzVector;
		float MissingPiPx = PionMissVec->Px();
		float MissingPiPy = PionMissVec->Py();
		float MissingPiPz = PionMissVec->Pz();
		NewPion->SetXYZM(MissingPiPx,MissingPiPy,MissingPiPz,PiMass);
	


		if(NPiP == 1){
			PiPP = sqrt(PiPPx * PiPPx + PiPPy * PiPPy + PiPPz * PiPPz);
			PiMP = NewPion->Mag();
		}
		
		if(NPiM == 1){
			PiMP = sqrt(PiMPx * PiPPx + PiMPy * PiMPy + PiMPz * PiMPz);
			PiPP = NewPion->Mag();			
		}
		
		PiZP = sqrt(PairPx * PairPx + PairPy * PairPy + PairPz * PairPz);
		Gamma1E = sqrt(Gamma1Px * Gamma1Px + Gamma1Py * Gamma1Py + Gamma1Pz * Gamma1Pz);
		Gamma2E = sqrt(Gamma2Px * Gamma2Px + Gamma2Py * Gamma2Py + Gamma2Pz * Gamma2Pz);



		TLorentzVector* Omega = new TLorentzVector;
		* Omega =  *PiZero + *Pion + *NewPion;
	    OmegaMass = Omega->M();

		//Obtain the Missing Mass Vector


		//W Calculations

		TLorentzVector* WElecCal = new TLorentzVector;
		

		TLorentzVector* NSTAR = new TLorentzVector;



		//Omega->SetXYZM(TripletPx,TripletPy,TripletPz,OmegaMesonMass);



		//if(abs(ProtonMassCal - ProtonMass) < 0.1) Proton->SetXYZM(Proton->Px(),Proton->Py(),Proton->Pz(),ProtonMass);
		if(abs(TripletMass-0.782) < 0.05){
			NOmega++;
			Omega->SetXYZM(TripletPx,TripletPy,TripletPz,OmegaMesonMass);

		}

		*WElecCal = *EBeam + *ProtonTarget - *Electron;
		W_Leptonic = WElecCal->M();


		*NSTAR = *Omega + *Proton;
		W_Hadronic = NSTAR->M();
		

		float PionPx = Pion->Px();
		float PionPy = Pion->Py();
		float PionPz = Pion->Pz();

		float NewPionPx = NewPion->Px();
		float NewPionPy = NewPion->Py();
		float NewPionPz = NewPion->Pz();
	
/*
		TVector3 ProtonFinalVec(Proton->Px(),Proton->Py(),Proton->Pz());
		TVector3 PiPThreeVec(PionPx,PionPy,PionPz);
		TVector3 PiMThreeVec(NewPionPx,NewPionPy,NewPionPz);
		TVector3 ProdPlane = PiPThreeVec.Cross(PiMThreeVec);
		TVector3 OmegaThreeVec(Omega->Px(),Omega->Py(),Omega->Pz());
		TVector3 DecayPlane = OmegaThreeVec.Cross(ProtonFinalVec);


		TVector3 FinalElec(ElectronPx,ElectronPy,ElectronPz);
		TVector3 VirtualPhotonPlane = ElectronBeam.Cross(FinalElec);


		//Phi= TMath::ACos(ProdPlane.Dot(DecayPlane)/(ProdPlane.Mag() * DecayPlane.Mag()));
		Phi_2 = TMath::ACos(ProdPlane.Dot(DecayPlane)/(ProdPlane.Mag() * DecayPlane.Mag()));
		//Phi = TMath::ACos(ProdPlane.Dot(DecayPlane)/(ProdPlane.Mag() * DecayPlane.Mag()));
		Phi = TMath::ACos(ProdPlane.Dot(VirtualPhotonPlane)/(ProdPlane.Mag() * VirtualPhotonPlane.Mag()));
*/


		TVector3 ProtonFinalVec(ProtonFinalPx,ProtonFinalPy,ProtonFinalPz);
		TVector3 PiPThreeVec(PiPPx,PiPPy,PiPPz);
		TVector3 PiMThreeVec(PiMPx,PiMPy,PiMPz);
		TVector3 ProdPlane = PiPThreeVec.Cross(PiMThreeVec);
		TVector3 OmegaThreeVec(TripletPx,TripletPy,TripletPz);
		TVector3 DecayPlane = OmegaThreeVec.Cross(ProtonFinalVec);


		TVector3 FinalElec(ElectronPx,ElectronPy,ElectronPz);

		// lepton plane normal
		TVector3 ElecPlane = ElectronBeam.Cross(FinalElec);

		// virtual photon momentum
		TVector3 VirtualGamma = ElectronBeam - FinalElec;

		// hadron plane normal
		TVector3 HadronPlane = VirtualGamma.Cross(OmegaThreeVec);

		Phi_2 = TMath::ACos(ProdPlane.Dot(DecayPlane)/(ProdPlane.Mag() * DecayPlane.Mag()));
	//	Phi = TMath::ACos(HadronPlane.Dot(ElecPlane)/(HadronPlane.Mag() * ElecPlane.Mag()));

		float CosPhi = HadronPlane.Dot(ElecPlane)/(HadronPlane.Mag() * ElecPlane.Mag());
		TVector3 CrossPlane = HadronPlane.Cross(OmegaThreeVec);


		float SinPhi = ((ElecPlane.Cross(HadronPlane)).Dot(VirtualGamma))/(VirtualGamma.Mag()* HadronPlane.Mag() * ElecPlane.Mag());

		Phi = TMath::ATan2(SinPhi,CosPhi);

		if(Phi < 0) Phi = Phi + 2 * TMath::Pi();


		nu = ElecBeamE - sqrt(ElectronPx * ElectronPx + ElectronPy * ElectronPy + ElectronPz * ElectronPz + ElecMass * ElecMass);

		x = Q2/(2 * ProtonMass * nu);

		Theta = TMath::ACos(1 - Q2/(2 * ElecBeamE * sqrt(ElectronPx * ElectronPx + ElectronPy * ElectronPy + ElectronPz * ElectronPz + ElecMass * ElecMass) ));

		MX2 = MissingMass2;
		NP2 = NP;
		NElec2 = NElec;
		NPiP2 = NPiP;
		NPiM2 = NPiM;
		NGamma2 = NGamma;


		OmegaTree->Fill();

	}

	fout->cd();
	OmegaTree->Write();

	fout->Close();


}

