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

void FirstNtuplizer(int Opt){


	TString Torus;
	TString infile;

	if(Opt == 0) Torus = "Torus+1";
	if(Opt == 1) Torus = "Torus-1";
	//if(Opt == 2) Name = "Both";

	if(Opt == 0) infile = "Torus+1_PiPi.root";
	if(Opt == 1) infile = "Torus-1_PiPi.root";	
	//if(Opt == 2) infile = "/Users/zhaozhongshi/Desktop/TempDownload/Lamar/OmegaAna/NSTAR/MakeNewPlots/PiPi_Both.root";	



	TFile * fin = new TFile(infile.Data());
	fin->cd();



	int PairID;

	float PairMass;
	float PairE;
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



	float OmegaMesonMass = 0.782;

	float ElecMass = 0.000511;
	float ElecBeamE = 10.6;

	float PMass = 0.938;
	float PEnergy = 0;

	float PionMass = 0.13957039;
	float PionZeroMass = 0.1349768;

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

	TLorentzVector * Proton = new TLorentzVector;
	TLorentzVector * OldMissingVec = new TLorentzVector;



	ProtonTarget->SetXYZM(0,0,0,ProtonMass);

	TTree * GammaPairTree = (TTree * ) fin->Get("GammaPairTree");
	GammaPairTree->SetBranchAddress("EvtHelicity",&EvtHelicity);
	GammaPairTree->SetBranchAddress("PairID",&PairID);

	GammaPairTree->SetBranchAddress("TripletMass",&TripletMass);
	GammaPairTree->SetBranchAddress("PairMass",&PairMass);
	GammaPairTree->SetBranchAddress("PairE",&PairE);
	GammaPairTree->SetBranchAddress("MissingMass",&MissingMass);
	GammaPairTree->SetBranchAddress("tVec",&tVec);
	GammaPairTree->SetBranchAddress("NGamma",&NGamma);
	GammaPairTree->SetBranchAddress("TripletPx",&TripletPx);
	GammaPairTree->SetBranchAddress("TripletPy",&TripletPy);
	GammaPairTree->SetBranchAddress("TripletPz",&TripletPz);
	GammaPairTree->SetBranchAddress("TripletE",&TripletE);

	GammaPairTree->SetBranchAddress("PairPx",&PairPx);
	GammaPairTree->SetBranchAddress("PairPy",&PairPy);
	GammaPairTree->SetBranchAddress("PairPz",&PairPz);




	GammaPairTree->SetBranchAddress("MissingPx",&MissingPx);
	GammaPairTree->SetBranchAddress("MissingPy",&MissingPy);
	GammaPairTree->SetBranchAddress("MissingPz",&MissingPz);
	GammaPairTree->SetBranchAddress("MissingE",&MissingE);

	GammaPairTree->SetBranchAddress("PiPPx",&PiPPx);
	GammaPairTree->SetBranchAddress("PiPPy",&PiPPy);
	GammaPairTree->SetBranchAddress("PiPPz",&PiPPz);

	GammaPairTree->SetBranchAddress("PiMPx",&PiMPx);
	GammaPairTree->SetBranchAddress("PiMPy",&PiMPy);
	GammaPairTree->SetBranchAddress("PiMPz",&PiMPz);

	GammaPairTree->SetBranchAddress("ElectronPxVec",&ElectronPxVec);
	GammaPairTree->SetBranchAddress("ElectronPyVec",&ElectronPyVec);
	GammaPairTree->SetBranchAddress("ElectronPzVec",&ElectronPzVec);



	GammaPairTree->SetBranchAddress("ProtonPxVec",&ProtonPxVec);
	GammaPairTree->SetBranchAddress("ProtonPyVec",&ProtonPyVec);
	GammaPairTree->SetBranchAddress("ProtonPzVec",&ProtonPzVec);

	GammaPairTree->SetBranchAddress("NElec",&NElec);
	GammaPairTree->SetBranchAddress("NP",&NP);
	GammaPairTree->SetBranchAddress("NPiP",&NPiP);
	GammaPairTree->SetBranchAddress("NPiM",&NPiM);
	GammaPairTree->SetBranchAddress("NGamma",&NGamma);

	GammaPairTree->SetBranchAddress("TripletE",&TripletE);
	GammaPairTree->SetBranchAddress("QSquareVec",&QSquareVec);


	int EventID;
	float Q2;
	float t;
	float Theta;
	float Phi_2;
	float W_Hadronic;
	float W_Leptonic;

	float x;
	float Phi;
	float OmegaMass;
	float PiZeroMass;
	float MX2;
	float MX2_PiP;
	float MX2_PiM;
	float MX2_PiZ;
	float CosThetaStar;

	int NElec2;
	int NP2;
	int NPiP2;
	int NPiM2;
	int NGamma2;
	int NPiZero;
	int NOmega;
	int Helicity;
	int NPair;

	int TorusValue = Opt;


	TFile * fout = new TFile(Form("OutFile/Part_1_%s_PiPi.root",Torus.Data()),"RECREATE");
	fout->cd();

	TTree * OmegaTree = new TTree("OmegaTree","OmegaTree");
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
	OmegaTree->Branch("Theta",&Theta);
	OmegaTree->Branch("CosThetaStar",&CosThetaStar);
	
	OmegaTree->Branch("W_Leptonic",&W_Leptonic);

	//Masses
	OmegaTree->Branch("W_Hadronic",&W_Hadronic);
	OmegaTree->Branch("OmegaMass",&OmegaMass);
	OmegaTree->Branch("PiZeroMass",&PiZeroMass);
	OmegaTree->Branch("MX2",&MX2);
	OmegaTree->Branch("MX2_PiP",&MX2_PiP);
	OmegaTree->Branch("MX2_PiM",&MX2_PiM);
	OmegaTree->Branch("MX2_PiZ",&MX2_PiZ);


	int NEvents = GammaPairTree->GetEntries();

	//NEvents = 100000;

	float MissingMass2;

	for(int i = 0; i < NEvents; i++){

		if(i%100000 == 0) cout << "Now Working on Event i = " << i << endl;

		GammaPairTree->GetEntry(i);

		Helicity = EvtHelicity;
		NPair = PairID;

		NOmega = 0;
		NPiZero = 0;

		EventID = i;



		MissingMass2 = 999;
		Phi = 999;

		MX2_PiP = 999;
		MX2_PiM = 999;

		OldMissingVec->SetPxPyPzE(MissingPx,MissingPy,MissingPz,MissingE);




		float ProtonFinalPx;
		float ProtonFinalPy;
		float ProtonFinalPz;

		if(NElec != 1 || NPiP != 1 || NPiM != 1 ) continue;


		if(PairMass > 0.11 && PairMass < 0.16){ 
			NPiZero++;
		}


		Q2 = -1 * QSquareVec->at(0);


		if(NP == 1) t =  -1 * tVec->at(0);
		if(NP == 0){

			TLorentzVector * tVector = new TLorentzVector;

			* tVector =  *OldMissingVec - *ProtonTarget;

			t =  -1 * tVector->M2();




		}

		//TVector3 ProtonFinalVec(ProtonFinalPx,ProtonFinalPy,ProtonFinalPz);


		if(NP == 1){


			float ProtonPx2 = ProtonPxVec->at(0);
			float ProtonPy2 = ProtonPyVec->at(0);
			float ProtonPz2 = ProtonPzVec->at(0);

			Proton->SetXYZM(ProtonPx2,ProtonPy2,ProtonPz2,ProtonMass);

			TLorentzVector * ProtonAsMissVec = new TLorentzVector;

			*ProtonAsMissVec  = *Proton + *OldMissingVec;

			MissingMass2 = ProtonAsMissVec->M2();

			ProtonFinalPx = ProtonPx2;
			ProtonFinalPy = ProtonPy2;
			ProtonFinalPz = ProtonPz2;

		}





		if(NP == 0){ //Missing Proton

			ProtonFinalPx = OldMissingVec->Px();
			ProtonFinalPy = OldMissingVec->Py();
			ProtonFinalPz = OldMissingVec->Pz();
			Proton->SetPxPyPzE(MissingPx,MissingPy,MissingPz,MissingE);
			MissingMass2 = OldMissingVec->M2();

		}


		if(NPiP == 1){

			TLorentzVector * PionPlus = new TLorentzVector;
			TLorentzVector * PiPMissingVec = new TLorentzVector;
			PionPlus->SetXYZM(PiPPx,PiPPy,PiPPz,PionMass);

			*PiPMissingVec  = *PionPlus + *OldMissingVec;

			MX2_PiP = PiPMissingVec->M2();

		}

		if(NPiM == 1){

			TLorentzVector * PionMinus = new TLorentzVector;
			TLorentzVector * PiMMissingVec = new TLorentzVector;
			PionMinus->SetXYZM(PiMPx,PiMPy,PiMPz,PionMass);
			*PiMMissingVec  = *PionMinus + *OldMissingVec;
			MX2_PiM = PiMMissingVec->M2();

		}

		if(NPiP == 1 && NPiM == 1){

			TLorentzVector * PionZero = new TLorentzVector;
			TLorentzVector * PiZMissingVec = new TLorentzVector;
			PionZero->SetXYZM(PairPx,PairPy,PairPz,PionZeroMass);
			*PiZMissingVec  = *PionZero + *OldMissingVec;
			MX2_PiZ = PiZMissingVec->M2();


		}


		//W Calculations

		TLorentzVector* WElecCal = new TLorentzVector;
		TLorentzVector* Electron = new TLorentzVector;
		TLorentzVector* Omega = new TLorentzVector;
		TLorentzVector* NSTAR = new TLorentzVector;
	


		float ElectronPx = ElectronPxVec->at(0);
		float ElectronPy = ElectronPyVec->at(0);
		float ElectronPz = ElectronPzVec->at(0);

		float ProtonMassCal = Proton->M();

		Electron->SetXYZM(ElectronPx,ElectronPy,ElectronPz,ElecMass);

		Omega->SetXYZM(TripletPx,TripletPy,TripletPz,OmegaMesonMass);


		TVector3 OmegaVec(TripletPx,TripletPy,TripletPz);
		TVector3 VirtualPhoton(TripletPx,TripletPy,TripletPz);

		OmegaMass = TripletMass;
		PiZeroMass = PairMass;


		if(abs(ProtonMassCal - ProtonMass) < 0.1) Proton->SetXYZM(Proton->Px(),Proton->Py(),Proton->Pz(),ProtonMass);
		if(abs(TripletMass-0.782) < 0.05){
			Omega->SetXYZM(TripletPx,TripletPy,TripletPz,OmegaMesonMass);
			NOmega++;
		}

		*WElecCal = *EBeam + *ProtonTarget - *Electron;
		W_Leptonic = WElecCal->M();


		*NSTAR = *Omega + *Proton;
		W_Hadronic = NSTAR->M();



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

		float CosPhi = HadronPlane.Dot(ElecPlane)/(HadronPlane.Mag() * ElecPlane.Mag());
		TVector3 CrossPlane = HadronPlane.Cross(OmegaThreeVec);


		float SinPhi = ((ElecPlane.Cross(HadronPlane)).Dot(VirtualGamma))/(VirtualGamma.Mag()* HadronPlane.Mag() * ElecPlane.Mag());

		Phi = TMath::ATan2(SinPhi,CosPhi);

		if(Phi < 0) Phi = Phi + 2 * TMath::Pi();

		//	Phi = TMath::ACos(HadronPlane.Dot(ElecPlane)/(HadronPlane.Mag() * ElecPlane.Mag()));

		nu = ElecBeamE - sqrt(ElectronPx * ElectronPx + ElectronPy * ElectronPy + ElectronPz * ElectronPz + ElecMass * ElecMass);
	

		x = Q2/(2 * ProtonMass * nu);

		Theta = TMath::ACos(1 - Q2/(2 * ElecBeamE * sqrt(ElectronPx * ElectronPx + ElectronPy * ElectronPy + ElectronPz * ElectronPz + ElecMass * ElecMass) ));

		MX2 = MissingMass2;
		NP2 = NP;
		NElec2 = NElec;
		NPiP2 = NPiP;
		NPiM2 = NPiM;
		NGamma2 = NGamma;


		//N* Physics Make	
		TVector3 boost = -WElecCal->BoostVector();

		TLorentzVector VirtualPhoton = *EBeam - *Electron;
		VirtualPhoton.Boost(boost);
		TVector3 PVirtualPhotonStar = VirtualPhoton.Vect();
	
		TLorentzVector OmegaStar = *Omega;
		OmegaStar.Boost(boost);
		TVector3 POmegaStar = OmegaStar.Vect();
		double CosThetaStar = POmegaStar.Dot(PVirtualPhotonStar) /   (POmegaStar.Mag() * PVirtualPhotonStar.Mag());


		OmegaTree->Fill();

	}

	fout->cd();
	OmegaTree->Write();

	fout->Close();


}
