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


void IncEvt1D(){


	TLatex *lat = new TLatex();
	lat->SetNDC();
	lat->SetTextSize(0.038);

	//int Position = 5;

	gStyle->SetOptStat(0);
	TCanvas * c = new TCanvas("c","c",600,600);
	c->SetLeftMargin(0.12);
	c->cd();	

	float OmegaPDGMass = 0.782;

	int NPlots = 10;

	float x;
	float Q2;
	float W_Leptonic;
	float W_Hadronic;
	float Phi;
	float t;
	float OmegaMass;

	TFile * fin = new TFile("/Users/zhaozhongshi/Desktop/TempDownload/Lamar/OmegaAna/CLAS12Omega/Ntuplizer/OutFile/All.root");
	fin->cd();

	

	TTree * OmegaTree = (TTree * ) fin->Get("OmegaTree");
	OmegaTree->SetBranchAddress("x",&x);
	OmegaTree->SetBranchAddress("Q2",&Q2);
	OmegaTree->SetBranchAddress("W_Leptonic",&W_Leptonic);
	OmegaTree->SetBranchAddress("W_Hadronic",&W_Hadronic);
	OmegaTree->SetBranchAddress("Phi",&Phi);
	OmegaTree->SetBranchAddress("t",&t);
	OmegaTree->SetBranchAddress("OmegaMass",&OmegaMass);


	TH1D * xHis = new TH1D("xHis","",100,0.0001,0.1);
	xHis->GetXaxis()->SetTitle("x");
	xHis->GetYaxis()->SetTitle("Number of #omega(782) Events");
	xHis->SetTitle("Bjorken x Distribution");
	xHis->GetXaxis()->CenterTitle();
	xHis->GetYaxis()->CenterTitle();
	xHis->GetYaxis()->SetTitleOffset(1.7);
	xHis->SetMarkerStyle(20);
	xHis->SetMarkerColor(1);
	xHis->SetLineColor(1);
	xHis->SetMarkerSize(1);

	TH1D * Q2His = new TH1D("Q2His","",100,0,8);
	Q2His->GetXaxis()->SetTitle("Q^{2} (GeV^{2})");
	Q2His->GetYaxis()->SetTitle("Number of #omega(782) Events");
	Q2His->SetTitle("Virtuality Q^{2} Distribution");
	Q2His->GetXaxis()->CenterTitle();
	Q2His->GetYaxis()->CenterTitle();
	Q2His->GetYaxis()->SetTitleOffset(1.7);
	Q2His->SetMarkerStyle(20);
	Q2His->SetMarkerColor(1);
	Q2His->SetLineColor(1);
	Q2His->SetMarkerSize(1);


	TH1D * tHis = new TH1D("tHis","",100,0,5);
	tHis->GetXaxis()->SetTitle("|t| (GeV^{2})");
	tHis->GetYaxis()->SetTitle("Number of #omega(782) Events");
	tHis->SetTitle("|t| Distribution");
	tHis->GetXaxis()->CenterTitle();
	tHis->GetYaxis()->CenterTitle();
	tHis->GetYaxis()->SetTitleOffset(1.7);
	tHis->SetMarkerStyle(20);
	tHis->SetMarkerColor(1);
	tHis->SetLineColor(1);
	tHis->SetMarkerSize(1);

	TH1D * W_LeptonicHis = new TH1D("W_LeptonicHis","",100,1.7,5.0);
	W_LeptonicHis->GetXaxis()->SetTitle("W (GeV)");
	W_LeptonicHis->GetYaxis()->SetTitle("Number of #omega(782) Events");
	W_LeptonicHis->SetTitle("W Distribution");
	W_LeptonicHis->GetXaxis()->CenterTitle();
	W_LeptonicHis->GetYaxis()->CenterTitle();
	W_LeptonicHis->GetYaxis()->SetTitleOffset(1.7);
	W_LeptonicHis->SetMarkerStyle(20);
	W_LeptonicHis->SetMarkerColor(1);
	W_LeptonicHis->SetLineColor(1);
	W_LeptonicHis->SetMarkerSize(1);


	TH1D * W_HadronicHis = new TH1D("W_HadronicHis","",100,1.7,5.0);
	W_HadronicHis->GetXaxis()->SetTitle("W (GeV)");
	W_HadronicHis->GetYaxis()->SetTitle("Number of #omega(782) Events");
	W_HadronicHis->SetTitle("W Distribution");
	W_HadronicHis->GetXaxis()->CenterTitle();
	W_HadronicHis->GetYaxis()->CenterTitle();
	W_HadronicHis->GetYaxis()->SetTitleOffset(1.7);
	W_HadronicHis->SetMarkerStyle(20);
	W_HadronicHis->SetMarkerColor(2);
	W_HadronicHis->SetLineColor(1);
	W_HadronicHis->SetMarkerSize(1);

	TH1D * PhiHis = new TH1D("PhiHis","",100,0,3.2);
	PhiHis->GetXaxis()->SetTitle("#phi (Rad)");
	PhiHis->GetYaxis()->SetTitle("Number of #omega(782) Events");
	PhiHis->SetTitle("#omega(782) Scattering-Reaction Angle #phi Distribution");
	PhiHis->GetXaxis()->CenterTitle();
	PhiHis->GetYaxis()->CenterTitle();
	PhiHis->GetYaxis()->SetTitleOffset(1.7);
	PhiHis->SetMarkerStyle(20);
	PhiHis->SetMarkerColor(1);
	PhiHis->SetLineColor(1);
	PhiHis->SetMarkerSize(1);


	int NEvents = OmegaTree->GetEntries();

	for(int i = 0; i < NEvents; i++){

		if(i%1000000 == 0) cout << "i = " << i << endl;
	 
		OmegaTree->GetEntry(i);
		if(abs(OmegaMass - OmegaPDGMass) > 0.1) continue;

		xHis->Fill(x);
		tHis->Fill(t);
		Q2His->Fill(Q2);
		W_LeptonicHis->Fill(W_Leptonic);
		W_HadronicHis->Fill(W_Hadronic);
		PhiHis->Fill(Phi);

	}
	


	c->cd();


	xHis->Draw("ep");
	c->SaveAs("Plots/xHis.png");

	tHis->Draw("ep");
	c->SaveAs("Plots/tHis.png");
	
	Q2His->Draw("ep");
	c->SaveAs("Plots/Q2His.png");
	

	TLegend * legend =  new TLegend(0.20,0.55,0.60,0.70,NULL,"brNDC") ; 
	legend->SetBorderSize(0);
	legend->SetTextSize(0.035);
	legend->SetTextFont(42);
	legend->SetFillStyle(0);
	legend->SetLineWidth(2);



	W_LeptonicHis->Draw("ep");
	W_HadronicHis->Draw("epSAME");
	
	legend->AddEntry(W_LeptonicHis,"W = |p_{p} + p_{e} - p_{e'}|");
	legend->AddEntry(W_HadronicHis,"W = |#sum_{h^{i}} p_{h^{i}}|");

	legend->Draw("SAME");

	c->SaveAs("Plots/WHis.png");

	
	PhiHis->Draw("ep");
	c->SaveAs("Plots/PhiHis.png");


	fin->Close();


}
