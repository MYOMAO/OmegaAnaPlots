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






using namespace std;

using std::cout;
using std::endl;

void FinalSkim(){

	gStyle->SetOptStat(0);
	TCanvas * c = new TCanvas("c","c",600,600);
	c->SetLeftMargin(0.12);
	c->cd();	

	float OmegaPDGMass = 0.782;

	int NPlots = 10;

	
	int NP;
	int NElec;
	int NPiP;
	int NPiM;
	int NGamma;

	float x;
	float Q2;
	float W_Leptonic;
	float W_Hadronic;
	float Phi;
	float t;
	float OmegaMass;
	float PiZeroMass;
	float MX2;


	int Type;

	TFile * fin = new TFile("OutFile/Both.root");
	fin->cd();


	TTree *  OmegaTree = (TTree *) fin->Get("OmegaTree");
	OmegaTree->SetBranchAddress("x",&x);
	OmegaTree->SetBranchAddress("Q2",&Q2);
	OmegaTree->SetBranchAddress("W_Leptonic",&W_Leptonic);
	OmegaTree->SetBranchAddress("W_Hadronic",&W_Hadronic);
	OmegaTree->SetBranchAddress("Phi",&Phi);
	OmegaTree->SetBranchAddress("t",&t);
	OmegaTree->SetBranchAddress("OmegaMass",&OmegaMass);
	OmegaTree->SetBranchAddress("PiZeroMass",&PiZeroMass);
	OmegaTree->SetBranchAddress("MX2",&MX2);
	OmegaTree->SetBranchAddress("NP",&NP);
	OmegaTree->SetBranchAddress("NElec",&NElec);
	OmegaTree->SetBranchAddress("NPiP",&NPiP);
	OmegaTree->SetBranchAddress("NPiM",&NPiM);
	OmegaTree->SetBranchAddress("NGamma",&NGamma);

	TFile * fout = new TFile("OutFile/Skim.root","RECREATE");
	fout->cd();


	TTree * OmegaTree_new = (TTree *) OmegaTree->CloneTree(0);
	OmegaTree_new->Branch("Type",&Type);

	int NEvents = OmegaTree->GetEntries();

	//NEvents = 10000;

	for(int i = 0; i < NEvents; i++){

		if(i%1000000 == 0) cout << "i = " << i << endl;
	 
		OmegaTree->GetEntry(i);

		if(NP == 1 && NPiP == 1 && NPiM == 1 && NGamma > 1 && NElec == 1 && PiZeroMass > 0.11 && PiZeroMass < 0.16 && abs(MX2 - 0.938 * 0.938) < 0.1  ) Type = 0; //Fully Exclusive
		if(NP == 0 && NPiP == 1 && NPiM == 1 && NGamma > 1 && NElec == 1 && PiZeroMass > 0.11 && PiZeroMass < 0.16 && abs(MX2 - 0.938 * 0.938) < 0.1  ) Type = 1; //Fully Exclusive
		if((NP == 1 && (NPiP + NPiM == 1) && NGamma > 1 && NElec == 1) && PiZeroMass > 0.11 && PiZeroMass < 0.16 && abs(MX2 - 0.139 * 0.139) < 0.01) Type = 2; //Fully Exclusive

		if(((NP < 2 && NPiP == 1 && NPiM == 1 && NGamma > 1 && NElec == 1) && abs(PiZeroMass - 0.135) < 0.04 && abs(MX2 - 0.938 * 0.938) < 0.3 ) || ((NP == 1 && (NPiP + NPiM == 1) && NGamma > 1 && NElec == 1) && abs(PiZeroMass - 0.135) < 0.04 && abs(MX2 - 0.139 * 0.139) < 0.02) ) {

		//if(((NP < 2 && NPiP == 1 && NPiM == 1 && NGamma > 1 && NElec == 1) && PiZeroMass > 0.11 && PiZeroMass < 0.16 && abs(MX2 - 0.139 * 0.139) < 0.1 ) || ((NP == 1 && (NPiP + NPiM == 1) && NGamma > 1 && NElec == 1) && PiZeroMass > 0.11 && PiZeroMass < 0.16 && MX2 > -0.02 && MX2 < 0.05) ) {

		//if(((NP < 2 && NPiP == 1 && NPiM == 1 && NGamma > 1 && NElec == 1) && PiZeroMass > 0.09 && PiZeroMass < 0.18 && abs(MX2 - 0.938 * 0.938) < 0.2 ) || ((NP == 1 && (NPiP + NPiM == 1) && NGamma > 1 && NElec == 1) && PiZeroMass > 0.09 && PiZeroMass < 0.18 && abs(MX2 - 0.139 * 0.139) < 0.06) ) {

			OmegaTree_new->Fill();

		}//Cut

	}



	fout->cd();
	OmegaTree_new->Write();
	fout->Write();
	fout->Close();

}
