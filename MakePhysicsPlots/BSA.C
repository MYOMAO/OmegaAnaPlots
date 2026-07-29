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



void BSA(int Opt, int CutTypes){


	float xCut = 1;
	float Q2Cut = 2.0;
	float WCut = 2.3;
	const int NCut= 4;

	const int NAnalyzer = 3;

	TString CutTypeName[NCut] = {"Loose","Normal","Tight","LowBkgd"};
	TString CutName[NCut] = {"Loose Cuts","Normal Cuts","Tight Cuts","Low Bkgd Cuts"};

	TString AnaName[NAnalyzer] = {"ZZ","Mace","Ken"};


	TString InfileName = Form("OutRoot/%s/BSA_%s.root",AnaName[Opt].Data(),CutTypeName[CutTypes].Data());


	TString OutName = Form("%s_%s",AnaName[Opt].Data(),CutTypeName[CutTypes].Data());

	TLatex *lat = new TLatex();
	lat->SetNDC();
	lat->SetTextSize(0.038);

	//int Position = 5;

	gStyle->SetOptStat(0);
	TCanvas * c = new TCanvas("c","c",600,600);
	c->SetLeftMargin(0.12);
	c->SetBottomMargin(0.12);	
	c->cd();


	TF1 * BSAFunc = new TF1("BSAFunc","[0]* TMath::Sin(x)",0,2 *TMath::Pi());
	BSAFunc->SetParLimits(0,-0.3,0.3);
	
	TFile * fin = new TFile(InfileName.Data());
	fin->cd();

	TH1D * BSA = (TH1D * ) fin->Get("BSA");



	BSA->Fit(BSAFunc,"R");

	float ALU = BSAFunc->GetParameter(0);
	float ALUErr = BSAFunc->GetParError(0);
		
	c->cd();
	
	BSA->SetMinimum(-0.3);
	BSA->SetMaximum(0.3);

	BSA->Draw("ep");
	BSAFunc->Draw("SAME");

//	lat->DrawLatex(0.3,0.85,"ep -> e'p'#omega(782)");
//	lat->DrawLatex(0.3,0.80,"#omega(782) -> #pi^{+} #pi^{-}#pi^{0}");
	lat->DrawLatex(0.3,0.87,CutName[CutTypes].Data());
	lat->DrawLatex(0.3,0.82,"~100% of Torus+1");
	lat->DrawLatex(0.3,0.77,Form("W > %.1f GeV and Q^{2} > %.1f GeV",WCut,Q2Cut));
	lat->DrawLatex(0.3,0.72,Form("A_{LU}^{sin#phi} = %.03f #pm  %.03f",ALU,ALUErr));


	c->SaveAs(Form("Plots/SystCheck/OmegaBSA_%s.png",OutName.Data()));


	fin->Close();

}
