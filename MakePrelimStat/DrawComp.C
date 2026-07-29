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


void DrawComp(int Opt){



	TLatex *lat = new TLatex();
	lat->SetNDC();
	lat->SetTextSize(0.038);

	//int Position = 5;

	gStyle->SetOptStat(0);
	TCanvas * c = new TCanvas("c","c",600,600);
	c->SetLeftMargin(0.12);
	c->SetBottomMargin(0.12);	
	c->cd();

	TString Torus;
	TString infile;

	if(Opt == 0) Torus = "Torus+1";
	if(Opt == 1) Torus = "Torus-1";
	//if(Opt == 2) Name = "Both";

	TString MissingFile;


	if(Opt == 0) MissingFile = "/Users/zhaozhongshi/Desktop/TempDownload/Lamar/OmegaAna/MissingAna/OutNtuple/MissingPions_Torus+1.root";
	if(Opt == 1) MissingFile = "/Users/zhaozhongshi/Desktop/TempDownload/Lamar/OmegaAna/MissingAna/OutNtuple/MissingPions_Torus-1.root";

	TString GoldenFile;


	if(Opt == 0) GoldenFile = "/Users/zhaozhongshi/Desktop/TempDownload/Lamar/OmegaAna/CLAS12Omega/Ntuplizer/OutFile/Part_1_Torus+1_PiPi.root";
	if(Opt == 1) GoldenFile = "/Users/zhaozhongshi/Desktop/TempDownload/Lamar/OmegaAna/CLAS12Omega/Ntuplizer/OutFile/Part_1_Torus-1_PiPi.root";

	TFile * Goldenfin = new TFile(GoldenFile.Data()); 
	Goldenfin->cd();

	TTree * OmegaTree = (TTree *) Goldenfin->Get("OmegaTree");


	TFile * Missingfin = new TFile(MissingFile.Data()); 
	Missingfin->cd();

	TTree * PionMissingTree = (TTree *) Missingfin->Get("PionMissingTree");


	float MX2_PiP;
	float MX2_PiP2;
	float MX2_PiM;
	float MX2_PiM2;

	float MX2_PiZ;
	float MX2_PiZ2;

	float OmegaMass;
	float OmegaMass2;

	float PiZeroMass;
	float PiZeroMass2;


	float OmegaMassPDG = 0.782;
	float OmegaMassWidth = 0.05;

	float PiZeroMassPDG = 0.135;
	float PiZeroMassWidth = 0.025;

	float PiMassPDG = 0.13957039;
	
	int NGamma;
	int NGamma2;

	OmegaTree->SetBranchAddress("MX2_PiP",&MX2_PiP);
	OmegaTree->SetBranchAddress("MX2_PiM",&MX2_PiM);
	OmegaTree->SetBranchAddress("MX2_PiZ",&MX2_PiZ);
	OmegaTree->SetBranchAddress("OmegaMass",&OmegaMass);
	OmegaTree->SetBranchAddress("PiZeroMass",&PiZeroMass);
	OmegaTree->SetBranchAddress("NGamma",&NGamma);

	PionMissingTree->SetBranchAddress("MX2_PiP",&MX2_PiP2);
	PionMissingTree->SetBranchAddress("MX2_PiM",&MX2_PiM2);
	PionMissingTree->SetBranchAddress("MX2_PiZ",&MX2_PiZ2);
	PionMissingTree->SetBranchAddress("OmegaMass",&OmegaMass2);
	PionMissingTree->SetBranchAddress("PiZeroMass",&PiZeroMass2);
	PionMissingTree->SetBranchAddress("NGamma",&NGamma2);

	int NEvents = PionMissingTree->GetEntries();
	int NEvents2 = OmegaTree->GetEntries();



	TH1D * PiPBeforeCutGolden = new TH1D("PiPBeforeCutFully Exclusive","",100,-0.5,2);
	PiPBeforeCutGolden->GetXaxis()->SetTitle("Missing #pi^{+} m_{X}^{2} (GeV^2)");
	PiPBeforeCutGolden->GetYaxis()->SetTitle("Counts");
	PiPBeforeCutGolden->SetTitle("Missing #pi^{2} Invariant Mass Distribution without Cuts");
	PiPBeforeCutGolden->GetXaxis()->CenterTitle();
	PiPBeforeCutGolden->GetYaxis()->CenterTitle();
	PiPBeforeCutGolden->GetYaxis()->SetTitleOffset(1.8);
	PiPBeforeCutGolden->GetXaxis()->SetTitleOffset(1.6);
	PiPBeforeCutGolden->SetMarkerStyle(20);
	PiPBeforeCutGolden->SetMarkerColor(1);
	PiPBeforeCutGolden->SetMarkerSize(1);
	PiPBeforeCutGolden->SetLineColor(1);



	TH1D * PiPBeforeCutMissing = new TH1D("PiPBeforeCutMissing #pi^{#pm}","",100,-0.5,2);
	PiPBeforeCutMissing->GetXaxis()->SetTitle("Missing #pi^{+} m_{X}^{2} (GeV^2)");
	PiPBeforeCutMissing->GetYaxis()->SetTitle("Counts");
	PiPBeforeCutMissing->SetTitle("Missing #pi^{2} Invariant Mass Distribution without Cuts");
	PiPBeforeCutMissing->GetXaxis()->CenterTitle();
	PiPBeforeCutMissing->GetYaxis()->CenterTitle();
	PiPBeforeCutMissing->GetYaxis()->SetTitleOffset(1.8);
	PiPBeforeCutMissing->GetXaxis()->SetTitleOffset(1.6);
	PiPBeforeCutMissing->SetMarkerStyle(20);
	PiPBeforeCutMissing->SetMarkerColor(1);
	PiPBeforeCutMissing->SetMarkerSize(1);
	PiPBeforeCutMissing->SetLineColor(1);
	
	//After

	TH1D * PiPAfterCutGolden = new TH1D("PiPAfterCutFully Exclusive","",100,-0.5,2);
	PiPAfterCutGolden->GetXaxis()->SetTitle("Missing #pi^{+} m_{X}^{2} (GeV^2)");
	PiPAfterCutGolden->GetYaxis()->SetTitle("Counts");
	PiPAfterCutGolden->SetTitle("Missing #pi^{2} Invariant Mass Distribution with Cuts");
	PiPAfterCutGolden->GetXaxis()->CenterTitle();
	PiPAfterCutGolden->GetYaxis()->CenterTitle();
	PiPAfterCutGolden->GetYaxis()->SetTitleOffset(1.8);
	PiPAfterCutGolden->GetXaxis()->SetTitleOffset(1.6);
	PiPAfterCutGolden->SetMarkerStyle(20);
	PiPAfterCutGolden->SetMarkerColor(1);
	PiPAfterCutGolden->SetMarkerSize(1);
	PiPAfterCutGolden->SetLineColor(1);



	TH1D * PiPAfterCutMissing = new TH1D("PiPAfterCutMissing #pi^{#pm}","",100,-0.5,2);
	PiPAfterCutMissing->GetXaxis()->SetTitle("Missing #pi^{+} m_{X}^{2} (GeV^2)");
	PiPAfterCutMissing->GetYaxis()->SetTitle("Counts");
	PiPAfterCutMissing->SetTitle("Missing #pi^{2} Invariant Mass Distribution with Cuts");
	PiPAfterCutMissing->GetXaxis()->CenterTitle();
	PiPAfterCutMissing->GetYaxis()->CenterTitle();
	PiPAfterCutMissing->GetYaxis()->SetTitleOffset(1.8);
	PiPAfterCutMissing->GetXaxis()->SetTitleOffset(1.6);
	PiPAfterCutMissing->SetMarkerStyle(20);
	PiPAfterCutMissing->SetMarkerColor(1);
	PiPAfterCutMissing->SetMarkerSize(1);
	PiPAfterCutMissing->SetLineColor(1);
	
	//Zoom Check

	TH1D * PiPAfterCutGoldenZoom = new TH1D("PiPAfterCutGoldenZoom","",100,-0.2,0.8);
	PiPAfterCutGoldenZoom->GetXaxis()->SetTitle("Missing #pi^{+} m_{X}^{2} (GeV^2)");
	PiPAfterCutGoldenZoom->GetYaxis()->SetTitle("Counts");
	PiPAfterCutGoldenZoom->SetTitle("Missing #pi^{+} Invariant Mass Distribution with Cuts");
	PiPAfterCutGoldenZoom->GetXaxis()->CenterTitle();
	PiPAfterCutGoldenZoom->GetYaxis()->CenterTitle();
	PiPAfterCutGoldenZoom->GetYaxis()->SetTitleOffset(1.8);
	PiPAfterCutGoldenZoom->GetXaxis()->SetTitleOffset(1.6);
	PiPAfterCutGoldenZoom->SetMarkerStyle(20);
	PiPAfterCutGoldenZoom->SetMarkerColor(1);
	PiPAfterCutGoldenZoom->SetMarkerSize(1);
	PiPAfterCutGoldenZoom->SetLineColor(1);



	TH1D * PiPAfterCutMissingZoom = new TH1D("PiPAfterCutMissingZoom","",100,-0.2,0.8);
	PiPAfterCutMissingZoom->GetXaxis()->SetTitle("Missing #pi^{+} m_{X}^{2} (GeV^2)");
	PiPAfterCutMissingZoom->GetYaxis()->SetTitle("Counts");
	PiPAfterCutMissingZoom->SetTitle("Missing #pi^{+} Invariant Mass Distribution with Cuts");
	PiPAfterCutMissingZoom->GetXaxis()->CenterTitle();
	PiPAfterCutMissingZoom->GetYaxis()->CenterTitle();
	PiPAfterCutMissingZoom->GetYaxis()->SetTitleOffset(1.8);
	PiPAfterCutMissingZoom->GetXaxis()->SetTitleOffset(1.6);
	PiPAfterCutMissingZoom->SetMarkerStyle(20);
	PiPAfterCutMissingZoom->SetMarkerColor(1);
	PiPAfterCutMissingZoom->SetMarkerSize(1);
	PiPAfterCutMissingZoom->SetLineColor(1);



	TH1D * PiMAfterCutGoldenZoom = new TH1D("PiMAfterCutGoldenZoom","",100,-0.2,0.8);
	PiMAfterCutGoldenZoom->GetXaxis()->SetTitle("Missing #pi^{-} m_{X}^{2} (GeV^2)");
	PiMAfterCutGoldenZoom->GetYaxis()->SetTitle("Counts");
	PiMAfterCutGoldenZoom->SetTitle("Missing #pi^{-} Invariant Mass Distribution with Cuts");
	PiMAfterCutGoldenZoom->GetXaxis()->CenterTitle();
	PiMAfterCutGoldenZoom->GetYaxis()->CenterTitle();
	PiMAfterCutGoldenZoom->GetYaxis()->SetTitleOffset(1.8);
	PiMAfterCutGoldenZoom->GetXaxis()->SetTitleOffset(1.6);
	PiMAfterCutGoldenZoom->SetMarkerStyle(20);
	PiMAfterCutGoldenZoom->SetMarkerColor(1);
	PiMAfterCutGoldenZoom->SetMarkerSize(1);
	PiMAfterCutGoldenZoom->SetLineColor(1);



	TH1D * PiMAfterCutMissingZoom = new TH1D("PiMAfterCutMissingZoom","",100,-0.2,0.8);
	PiMAfterCutMissingZoom->GetXaxis()->SetTitle("Missing #pi^{-} m_{X}^{2} (GeV^2)");
	PiMAfterCutMissingZoom->GetYaxis()->SetTitle("Counts");
	PiMAfterCutMissingZoom->SetTitle("Missing #pi^{-} Invariant Mass Distribution with Cuts");
	PiMAfterCutMissingZoom->GetXaxis()->CenterTitle();
	PiMAfterCutMissingZoom->GetYaxis()->CenterTitle();
	PiMAfterCutMissingZoom->GetYaxis()->SetTitleOffset(1.8);
	PiMAfterCutMissingZoom->GetXaxis()->SetTitleOffset(1.6);
	PiMAfterCutMissingZoom->SetMarkerStyle(20);
	PiMAfterCutMissingZoom->SetMarkerColor(1);
	PiMAfterCutMissingZoom->SetMarkerSize(1);
	PiMAfterCutMissingZoom->SetLineColor(1);




	//

	




	cout << "Working on Fully Exclusive" << endl;

	for(int i = 0; i < NEvents; i++){

		if(i%100000 == 0) cout << "i = " << i << endl;

		OmegaTree->GetEntry(i);

		if(NGamma > 2) continue;

		PiPBeforeCutGolden->Fill(MX2_PiP);
		if(abs(OmegaMass - OmegaMassPDG) < OmegaMassWidth  && abs(PiZeroMass - PiZeroMassPDG) < PiZeroMassWidth ){
			PiPAfterCutGolden->Fill(MX2_PiP);
			PiPAfterCutGoldenZoom->Fill(MX2_PiP);
			PiMAfterCutGoldenZoom->Fill(MX2_PiM);
		}



	}

	cout << "Working on Missing #pi^{#pm}" << endl;

	for(int i = 0; i < NEvents2; i++){

		if(i%100000 == 0) cout << "i = " << i << endl;
		
		PionMissingTree->GetEntry(i);

		if(NGamma2 > 2) continue;


		PiPBeforeCutMissing->Fill(MX2_PiP2);
		if(abs(OmegaMass2 - OmegaMassPDG) < OmegaMassWidth  && abs(PiZeroMass2 - PiZeroMassPDG) < PiZeroMassWidth ){
			PiPAfterCutMissing->Fill(MX2_PiP2);
			PiPAfterCutMissingZoom->Fill(MX2_PiP2);
			PiMAfterCutMissingZoom->Fill(MX2_PiM2);
		}

	}



	c->cd();

	PiPBeforeCutGolden->Draw("ep");
	c->SaveAs("Plots/Missing/PiPBeforeCutGolden.png");

	PiPBeforeCutMissing->Draw("ep");
	c->SaveAs("Plots/Missing/PiPBeforeCutMissing.png");

	PiPAfterCutGolden->Draw("ep");
	c->SaveAs("Plots/Missing/PiPAfterCutGolden.png");

	PiPAfterCutMissing->Draw("ep");
	c->SaveAs("Plots/Missing/PiPAfterCutMissing.png");


	PiPAfterCutGolden->SetLineColor(kRed);
	PiPAfterCutGolden->SetMarkerColor(kRed);


	PiPBeforeCutMissing->SetLineColor(kGreen);
	PiPBeforeCutMissing->SetMarkerColor(kGreen);
	

	PiPAfterCutMissing->SetLineColor(kBlue);
	PiPAfterCutMissing->SetMarkerColor(kBlue);



	TLegend * leg1 = new TLegend(0.40,0.58,0.75,0.73,NULL,"brNDC");
	leg1->SetBorderSize(0);
	leg1->SetTextSize(0.034);
	leg1->SetTextFont(42);
	leg1->SetFillStyle(0);
	leg1->SetLineWidth(1);
	leg1->AddEntry(PiPBeforeCutGolden,"Golden: Before Exclusivity Cuts","LP");
	leg1->AddEntry(PiPAfterCutGolden,"Golden: After Exclusivity Cuts","LP");


	TLegend * leg2 = new TLegend(0.40,0.58,0.75,0.73,NULL,"brNDC");
	leg2->SetBorderSize(0);
	leg2->SetTextSize(0.034);
	leg2->SetTextFont(42);
	leg2->SetFillStyle(0);
	leg2->SetLineWidth(1);
	leg2->AddEntry(PiPBeforeCutMissing,"Missing: Before Exclusivity Cuts","LP");
	leg2->AddEntry(PiPAfterCutMissing,"Missing: After Exclusivity Cuts","LP");



	TLegend * leg3 = new TLegend(0.40,0.58,0.75,0.73,NULL,"brNDC");
	leg3->SetBorderSize(0);
	leg3->SetTextSize(0.034);
	leg3->SetTextFont(42);
	leg3->SetFillStyle(0);
	leg3->SetLineWidth(1);
	leg3->AddEntry(PiPBeforeCutGolden,"Before: Fully Exclusive","LP");
	leg3->AddEntry(PiPBeforeCutMissing,"Before: Missing #pi^{#pm}","LP");

	TLegend * leg4 = new TLegend(0.40,0.58,0.75,0.73,NULL,"brNDC");
	leg4->SetBorderSize(0);
	leg4->SetTextSize(0.034);
	leg4->SetTextFont(42);
	leg4->SetFillStyle(0);
	leg4->SetLineWidth(1);
	leg4->AddEntry(PiPAfterCutGolden,"After: Fully Exclusive","LP");
	leg4->AddEntry(PiPAfterCutMissing,"After: Missing #pi^{#pm}","LP");


	PiPBeforeCutMissing->Draw("ep");
	PiPAfterCutMissing->Draw("epSAME");
	leg2->Draw("SAME");	
	c->SaveAs("Plots/Missing/UnNorm/Missing.png");

	PiPBeforeCutGolden->Draw("ep");	
	PiPAfterCutGolden->Draw("epSAME");
	leg1->Draw("SAME");	
	c->SaveAs("Plots/Missing/UnNorm/Golden.png");

	PiPBeforeCutGolden->Scale(1.0/PiPBeforeCutGolden->Integral());
	PiPAfterCutGolden->Scale(1.0/PiPAfterCutGolden->Integral());

	PiPBeforeCutMissing->Scale(1.0/PiPBeforeCutMissing->Integral());
	PiPAfterCutMissing->Scale(1.0/PiPAfterCutMissing->Integral());

	PiPAfterCutMissing->Draw("ep");
	PiPBeforeCutMissing->Draw("epSAME");
	leg2->Draw("SAME");	
	c->SaveAs("Plots/Missing/Comp/Missing.png");

	PiPAfterCutGolden->Draw("ep");
	PiPBeforeCutGolden->Draw("epSAME");
	leg1->Draw("SAME");	
	c->SaveAs("Plots/Missing/Comp/Golden.png");

	PiPBeforeCutGolden->Draw("ep");
	PiPBeforeCutMissing->Draw("epSAME");
	leg3->Draw("SAME");
	c->SaveAs("Plots/Missing/Comp/BeforeComp.png");

	PiPAfterCutMissing->Draw("ep");
	PiPAfterCutGolden->Draw("epSAME");
	leg4->Draw("SAME");
	c->SaveAs("Plots/Missing/Comp/AfterComp.png");
	


	PiPAfterCutGoldenZoom->SetLineColor(kRed);
	PiPAfterCutGoldenZoom->SetMarkerColor(kRed);

	PiPAfterCutMissingZoom->SetLineColor(kBlue);
	PiPAfterCutMissingZoom->SetMarkerColor(kBlue);


	PiPAfterCutGoldenZoom->Scale(1.0/PiPAfterCutGoldenZoom->Integral());
	PiPAfterCutMissingZoom->Scale(1.0/PiPAfterCutMissingZoom->Integral());


	PiPAfterCutMissingZoom->SetMinimum(0.0);
	PiPAfterCutMissingZoom->SetMaximum(0.05);
	
	PiPAfterCutMissingZoom->Draw("ep");
	PiPAfterCutGoldenZoom->Draw("epSAME");
	leg4->Draw("SAME");


	TLine * PiMassLine	= new TLine(PiMassPDG*PiMassPDG,0,PiMassPDG*PiMassPDG,0.05);
	PiMassLine->SetLineColor(6);
	PiMassLine->SetLineWidth(3);
	PiMassLine->SetLineStyle(2);

	PiMassLine->Draw("SAME");


	TLine * PiMassLineUp	= new TLine(PiMassPDG*PiMassPDG + 0.01,0,PiMassPDG*PiMassPDG + 0.01,0.05);
	PiMassLineUp->SetLineColor(kGreen);
	PiMassLineUp->SetLineWidth(3);
	PiMassLineUp->SetLineStyle(2);
	PiMassLineUp->Draw("SAME");

	TLine * PiMassLineDown	= new TLine(PiMassPDG*PiMassPDG - 0.01,0,PiMassPDG*PiMassPDG - 0.01,0.05);
	PiMassLineDown->SetLineColor(kGreen);
	PiMassLineDown->SetLineWidth(3);
	PiMassLineDown->SetLineStyle(2);
	PiMassLineDown->Draw("SAME");

	c->SaveAs("Plots/Missing/Comp/AfterCompZoom.png");

	c->SaveAs("Plots/Missing/Final/PiP.png");



	PiMAfterCutGoldenZoom->SetLineColor(kRed);
	PiMAfterCutGoldenZoom->SetMarkerColor(kRed);

	PiMAfterCutMissingZoom->SetLineColor(kBlue);
	PiMAfterCutMissingZoom->SetMarkerColor(kBlue);



	PiMAfterCutGoldenZoom->Scale(1.0/PiMAfterCutGoldenZoom->Integral());
	PiMAfterCutMissingZoom->Scale(1.0/PiMAfterCutMissingZoom->Integral());

	PiMAfterCutMissingZoom->SetMinimum(0.0);
	PiMAfterCutMissingZoom->SetMaximum(0.05);

	PiMAfterCutMissingZoom->Draw("ep");
	PiMAfterCutGoldenZoom->Draw("epSAME");
	leg4->Draw("SAME");

	PiMassLine->Draw("SAME");
	PiMassLineDown->Draw("SAME");
	PiMassLineUp->Draw("SAME");

	c->SaveAs("Plots/Missing/Final/PiM.png");


}


