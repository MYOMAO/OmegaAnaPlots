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



void QuickHeliPlot(){


	TLatex *lat = new TLatex();
	lat->SetNDC();
	lat->SetTextSize(0.038);

	//int Position = 5;

	gStyle->SetOptStat(0);
	TCanvas * c = new TCanvas("c","c",600,600);
	c->SetLeftMargin(0.12);
	c->SetBottomMargin(0.12);	
	c->cd();

	float OmegaPDGMass = 0.782;
	float SignalWidth = 0.1;
	float UpperLimit = OmegaPDGMass + SignalWidth;
	float LowerLimit = OmegaPDGMass - SignalWidth;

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
	int Helicity;

	int Type;


	TFile * fin = new TFile("OutFile/Skim.root");
	fin->cd();

	TTree *  OmegaTree = (TTree *) fin->Get("OmegaTree");
	OmegaTree->SetBranchAddress("Helicity",&Helicity);
	OmegaTree->SetBranchAddress("Type",&Type);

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

	int NEvents = OmegaTree->GetEntries();

	

	TH1D * HeliPlus = new TH1D("HeliPlus","",100,0.5,1.2);
	HeliPlus->GetYaxis()->SetTitle("N_{#omega}^{+} - N_{#omega}^{-}/N_{#omega}^{+} + N_{#omega}^{-}");
	HeliPlus->GetXaxis()->SetTitle("#phi (Rad)");
	HeliPlus->SetTitle("#omega(782) Beam Spin Asymmetry (Raw)");
	HeliPlus->GetXaxis()->CenterTitle();
	HeliPlus->GetYaxis()->CenterTitle();
	HeliPlus->GetYaxis()->SetTitleOffset(1.6);
	HeliPlus->GetXaxis()->SetTitleOffset(1.5);
	HeliPlus->SetMarkerStyle(20);
	HeliPlus->SetMarkerColor(1);
	HeliPlus->SetMarkerSize(1);
	HeliPlus->SetLineColor(1);




	TH1D * HeliMinus = new TH1D("HeliMinus","",100,0.5,1.2);
	HeliMinus->GetYaxis()->SetTitle("N_{#omega}^{+} - N_{#omega}^{-}/N_{#omega}^{+} + N_{#omega}^{-}");
	HeliMinus->GetXaxis()->SetTitle("#phi (Rad)");
	HeliMinus->SetTitle("#omega(782) Beam Spin Asymmetry (Raw)");
	HeliMinus->GetXaxis()->CenterTitle();
	HeliMinus->GetYaxis()->CenterTitle();
	HeliMinus->GetYaxis()->SetTitleOffset(1.6);
	HeliMinus->GetXaxis()->SetTitleOffset(1.5);
	HeliMinus->SetMarkerStyle(20);
	HeliMinus->SetMarkerColor(2);
	HeliMinus->SetMarkerSize(1);
	HeliMinus->SetLineColor(2);



	TLegend * leg = new TLegend(0.15,0.65,0.40,0.80,NULL,"brNDC");	
	leg->SetBorderSize(0);
	leg->SetTextSize(0.034);
	leg->SetTextFont(42);
	leg->SetFillStyle(0);
	leg->SetLineWidth(1);
		
	for(int i = 0; i < NEvents; i++){

		if(i%1000000 == 0) cout << "i = " << i << endl;
		OmegaTree->GetEntry(i);

		if(Type == 0 && Helicity == -1) HeliMinus->Fill(OmegaMass);	
		if(Type == 0 && Helicity == 1) HeliPlus->Fill(OmegaMass);	
	
	}
	
	c->cd();

	HeliPlus->Draw("ep");
	HeliMinus->Draw("epSAME");

	leg->AddEntry(HeliPlus,"Helicity: +1","LP");
	leg->AddEntry(HeliMinus,"Helicity: -1","LP");

	lat->DrawLatex(0.55,0.7,"Torus + 1");
	
	leg->Draw("SAME");
	c->SaveAs("HeliComp0.png");
}
