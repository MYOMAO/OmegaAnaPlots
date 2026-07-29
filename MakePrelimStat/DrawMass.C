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



void DrawMass(){

	float PiMassPDG = 0.13957039;
	float PMassPDG = 0.938;


	TLatex *lat = new TLatex();
	lat->SetNDC();
	lat->SetTextSize(0.038);


	gStyle->SetOptStat(0);
	TCanvas * c = new TCanvas("c","c",600,600);
	c->SetLeftMargin(0.12);
	c->SetBottomMargin(0.12);	
	c->SetRightMargin(0.12);	

	c->cd();


	TH1D * MX2His = new TH1D("MX2His","",200,-1,2);
	MX2His->GetXaxis()->SetTitle("m_{X}^{2} (GeV^{2})");
	MX2His->GetYaxis()->SetTitle("Events");
	MX2His->SetTitle("Inclusive Missing Mass m_{X}^{2} Distribution Before Cuts");
	MX2His->GetXaxis()->CenterTitle();
	MX2His->GetYaxis()->CenterTitle();
	MX2His->GetYaxis()->SetTitleOffset(1.8);
	MX2His->GetXaxis()->SetTitleOffset(1.6);

	MX2His->SetMarkerSize(1);
	MX2His->SetMarkerColor(1);
	MX2His->SetLineColor(1);
	MX2His->SetMarkerStyle(20);


	TFile * fin = new TFile("/Users/zhaozhongshi/Desktop/TempDownload/Lamar/OmegaAna/CLAS12Omega/Ntuplizer/OutFile/All.root");
	fin->cd();

	float MX2;
	int NGamma;


	TTree * OmegaTree = (TTree *) fin->Get("OmegaTree");
	OmegaTree->SetBranchAddress("MX2",&MX2);
	OmegaTree->SetBranchAddress("NGamma",&NGamma);
	
	int NEvents = OmegaTree->GetEntries();

	for(int i = 0; i < NEvents; i++){

		if(i%100000 == 0) cout << "i = " << i << endl;

		OmegaTree->GetEntry(i);

		MX2His->Fill(MX2);

	}

	c->cd();
	MX2His->SetMaximum(550000);
	MX2His->Draw("ep");


	TLine * PiMassLine	= new TLine(PiMassPDG*PiMassPDG,0,PiMassPDG*PiMassPDG,550000);
	PiMassLine->SetLineColor(6);
	PiMassLine->SetLineWidth(3);
	PiMassLine->SetLineStyle(2);

	PiMassLine->Draw("SAME");


	TLine * PiMassLineUp	= new TLine(PiMassPDG*PiMassPDG + 0.01,0,PiMassPDG*PiMassPDG + 0.01,550000);
	PiMassLineUp->SetLineColor(kGreen);
	PiMassLineUp->SetLineWidth(3);
	PiMassLineUp->SetLineStyle(2);
	PiMassLineUp->Draw("SAME");

	TLine * PiMassLineDown	= new TLine(PiMassPDG*PiMassPDG - 0.01,0,PiMassPDG*PiMassPDG - 0.01,550000);
	PiMassLineDown->SetLineColor(kGreen);
	PiMassLineDown->SetLineWidth(3);
	PiMassLineDown->SetLineStyle(2);
	PiMassLineDown->Draw("SAME");



	TLine * PMassLineUp	= new TLine(PMassPDG*PMassPDG + 0.1,0,PMassPDG*PMassPDG + 0.1,550000);
	PMassLineUp->SetLineColor(kRed);
	PMassLineUp->SetLineWidth(3);
	PMassLineUp->SetLineStyle(2);
	PMassLineUp->Draw("SAME");

	TLine * PMassLineDown	= new TLine(PMassPDG*PMassPDG - 0.1,0,PMassPDG*PMassPDG - 0.1,550000);
	PMassLineDown->SetLineColor(kRed);
	PMassLineDown->SetLineWidth(3);
	PMassLineDown->SetLineStyle(2);
	PMassLineDown->Draw("SAME");


	c->SaveAs("Plots/Mass/MX2His.png");


	TF1 * OmegaPeak = new TF1("OmegaPeak","([0]/(TMath::Sqrt(2 * TMath::Pi()) * [2])) * TMath::Exp(-(x-[1])*(x-[1])/(2 * [2] * [2]))+ [3] + [4] * x + [5] * x * x",0.65,0.95);
	OmegaPeak->SetParLimits(0,0,20000);
	OmegaPeak->SetParLimits(1,0.760,0.80);
	OmegaPeak->SetParLimits(2,0.010,0.05);
	OmegaPeak->SetParLimits(3,0,10000);
	OmegaPeak->SetParLimits(4,-5000,-100);
	OmegaPeak->SetParLimits(5,5,10000);

	OmegaPeak->SetLineColor(6);


	TH1D * Total = new TH1D("Total","",200,0.5,1.2);
	Total->GetXaxis()->SetTitle("m_{#pi^{+}#pi^{-}#pi^{0}} (GeV)");
	Total->GetYaxis()->SetTitle("Events");
	Total->SetTitle("Summary of #omega(782) Invariant Mass Distributions");
	Total->GetXaxis()->CenterTitle();
	Total->GetYaxis()->CenterTitle();
	Total->GetYaxis()->SetTitleOffset(1.8);
	Total->GetXaxis()->SetTitleOffset(1.6);
	Total->SetMarkerSize(1);
	Total->SetMarkerColor(1);
	Total->SetLineColor(1);
	Total->SetMarkerStyle(20);


	TH1D * Golden = new TH1D("Golden","",200,0.5,1.2);
	Golden->GetXaxis()->SetTitle("m_{#pi^{+}#pi^{-}#pi^{0}} (GeV)");
	Golden->GetYaxis()->SetTitle("Events");
	Golden->SetTitle("Summary of #omega(782) Invariant Mass Distributions");
	Golden->GetXaxis()->CenterTitle();
	Golden->GetYaxis()->CenterTitle();
	Golden->GetYaxis()->SetTitleOffset(1.8);
	Golden->GetXaxis()->SetTitleOffset(1.6);
	Golden->SetMarkerSize(1);
	Golden->SetMarkerColor(2);
	Golden->SetLineColor(2);
	Golden->SetMarkerStyle(20);


	TH1D * MissingProton = new TH1D("MissingProton","",200,0.5,1.2);
	MissingProton->GetXaxis()->SetTitle("m_{#pi^{+}#pi^{-}#pi^{0}} (GeV)");
	MissingProton->GetYaxis()->SetTitle("Events");
	MissingProton->SetTitle("Summary of #omega(782) Invariant Mass Distributions");
	MissingProton->GetXaxis()->CenterTitle();
	MissingProton->GetYaxis()->CenterTitle();
	MissingProton->GetYaxis()->SetTitleOffset(1.8);
	MissingProton->GetXaxis()->SetTitleOffset(1.6);
	MissingProton->SetMarkerSize(1);
	MissingProton->SetMarkerColor(kGreen);
	MissingProton->SetLineColor(kGreen);
	MissingProton->SetMarkerStyle(20);



	TH1D * MissingPion = new TH1D("MissingPion","",200,0.5,1.2);
	MissingPion->GetXaxis()->SetTitle("m_{#pi^{+}#pi^{-}#pi^{0}} (GeV)");
	MissingPion->GetYaxis()->SetTitle("Events");
	MissingPion->SetTitle("Summary of #omega(782) Invariant Mass Distributions");
	MissingPion->GetXaxis()->CenterTitle();
	MissingPion->GetYaxis()->CenterTitle();
	MissingPion->GetYaxis()->SetTitleOffset(1.8);
	MissingPion->GetXaxis()->SetTitleOffset(1.6);
	MissingPion->SetMarkerSize(1);
	MissingPion->SetMarkerColor(kBlue);
	MissingPion->SetLineColor(kBlue);
	MissingPion->SetMarkerStyle(20);



	float OmegaMass;
	int Type;
	int NGamma2;

	TFile * fin2 = new TFile("/Users/zhaozhongshi/Desktop/TempDownload/Lamar/OmegaAna/CLAS12Omega/Ntuplizer/OutFile/Skim.root");
	fin2->cd();

	TTree * OmegaTree2 = (TTree *) fin2->Get("OmegaTree");
	OmegaTree2->SetBranchAddress("OmegaMass",&OmegaMass);
	OmegaTree2->SetBranchAddress("Type",&Type);
	OmegaTree2->SetBranchAddress("NGamma",&NGamma2);

	int NEvents2 = OmegaTree2->GetEntries();


	for(int i = 0; i < NEvents2; i++){

		if(i%100000 == 0) cout << "i = " << i << endl;


		OmegaTree2->GetEntry(i);

		Total->Fill(OmegaMass);

		if(Type == 0) Golden->Fill(OmegaMass);
		if(Type == 1) MissingProton->Fill(OmegaMass);
		if(Type == 2) MissingPion->Fill(OmegaMass);

	}








	

	Total->Fit(OmegaPeak,"R");
	Total->Draw("ep");
	OmegaPeak->Draw("SAME");



	float wPeak = OmegaPeak->GetParameter(1);
	float wPeakErr = OmegaPeak->GetParError(1);

	float wWidth = OmegaPeak->GetParameter(2);
	float wWidthErr = OmegaPeak->GetParError(2);


	float wYield = OmegaPeak->GetParameter(0)/0.7 * 200;
	float wYieldErr = OmegaPeak->GetParError(0)/0.7 * 200;



	float BkgdP0 = OmegaPeak->GetParameter(3);
	float BkgdP1 = OmegaPeak->GetParameter(4);
	float BkgdP2 = OmegaPeak->GetParameter(5);

	TF1 * OmegaBkgd = new TF1("OmegaBkgd","[0] + [1] * x + [2] * x * x",0.72,0.85);
	OmegaBkgd->SetParameter(0,BkgdP0);
	OmegaBkgd->SetParameter(1,BkgdP1);
	OmegaBkgd->SetParameter(2,BkgdP2);

	OmegaBkgd->SetLineWidth(2);
	OmegaBkgd->SetLineStyle(3);
	OmegaBkgd->SetLineColor(kBlue);

	OmegaBkgd->Draw("SAME");

	float Yield0 = wYield;

	cout << "Total Yield: " << wYield << endl;

	c->SaveAs("Plots/Mass/TotalFit.png");

	//Golden


	Golden->Draw("ep");
	Golden->Fit(OmegaPeak,"R");
	Golden->Draw("ep");
	OmegaPeak->Draw("SAME");


	wPeak = OmegaPeak->GetParameter(1);
	wPeakErr = OmegaPeak->GetParError(1);

	wWidth = OmegaPeak->GetParameter(2);
	wWidthErr = OmegaPeak->GetParError(2);

	wYield = OmegaPeak->GetParameter(0)/0.7 * 200;
	wYieldErr = OmegaPeak->GetParError(0)/0.7 * 200;



	BkgdP0 = OmegaPeak->GetParameter(3);
	BkgdP1 = OmegaPeak->GetParameter(4);
	BkgdP2 = OmegaPeak->GetParameter(5);


	OmegaBkgd->SetParameter(0,BkgdP0);
	OmegaBkgd->SetParameter(1,BkgdP1);
	OmegaBkgd->SetParameter(2,BkgdP2);

	OmegaBkgd->Draw("SAME");
	float Yield1 = wYield;


	cout << "Golden Yield: " << wYield << endl;

	c->SaveAs("Plots/Mass/GoldenFit.png");


	//Missing Proton


	MissingProton->Draw("ep");
	MissingProton->Fit(OmegaPeak,"R");
	MissingProton->Draw("ep");
	OmegaPeak->Draw("SAME");


	wPeak = OmegaPeak->GetParameter(1);
	wPeakErr = OmegaPeak->GetParError(1);

	wWidth = OmegaPeak->GetParameter(2);
	wWidthErr = OmegaPeak->GetParError(2);

	wYield = OmegaPeak->GetParameter(0)/0.7 * 200;
	wYieldErr = OmegaPeak->GetParError(0)/0.7 * 200;



	BkgdP0 = OmegaPeak->GetParameter(3);
	BkgdP1 = OmegaPeak->GetParameter(4);
	BkgdP2 = OmegaPeak->GetParameter(5);


	OmegaBkgd->SetParameter(0,BkgdP0);
	OmegaBkgd->SetParameter(1,BkgdP1);
	OmegaBkgd->SetParameter(2,BkgdP2);

	OmegaBkgd->Draw("SAME");


	cout << "Missing Proton Yield: " << wYield << endl;

	float Yield2 = wYield;
		
	c->SaveAs("Plots/Mass/MissingProtonFit.png");

	//Missing Pion


	MissingPion->Draw("ep");
	MissingPion->Fit(OmegaPeak,"R");
	MissingPion->Draw("ep");
	OmegaPeak->Draw("SAME");


	wPeak = OmegaPeak->GetParameter(1);
	wPeakErr = OmegaPeak->GetParError(1);

	wWidth = OmegaPeak->GetParameter(2);
	wWidthErr = OmegaPeak->GetParError(2);

	wYield = OmegaPeak->GetParameter(0)/0.7 * 200;
	wYieldErr = OmegaPeak->GetParError(0)/0.7 * 200;



	BkgdP0 = OmegaPeak->GetParameter(3);
	BkgdP1 = OmegaPeak->GetParameter(4);
	BkgdP2 = OmegaPeak->GetParameter(5);


	OmegaBkgd->SetParameter(0,BkgdP0);
	OmegaBkgd->SetParameter(1,BkgdP1);
	OmegaBkgd->SetParameter(2,BkgdP2);

	OmegaBkgd->Draw("SAME");

	float Yield3 = wYield;

	cout << "Missing Proton Yield: " << wYield << endl;

	c->SaveAs("Plots/Mass/MissingPionFit.png");


	TLegend * leg = new TLegend(0.46,0.65,0.78,0.88,NULL,"brNDC");
	leg->SetBorderSize(0);
	leg->SetTextSize(0.034);
	leg->SetTextFont(42);
	leg->SetFillStyle(0);
	leg->SetLineWidth(1);


	leg->AddEntry(Total,Form("Total: %.0f",Yield0),"LP");
	leg->AddEntry(Golden,Form("Fully Exclusive: %.0f",Yield1),"LP");
	leg->AddEntry(MissingProton,Form("Missing Proton: %.0f",Yield2),"LP");
	leg->AddEntry(MissingPion,Form("Missing #pi^{#pm}: %.0f",Yield3),"LP");


	Total->Draw("ep");
	Golden->Draw("epSAME");
	MissingProton->Draw("epSAME");
	MissingPion->Draw("epSAME");

	leg->Draw("SAME");

	c->SaveAs("Plots/Mass/Inclusive.png");


}
