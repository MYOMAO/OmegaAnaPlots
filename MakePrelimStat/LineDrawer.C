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



void LineDrawer(){
	
	TLatex *lat = new TLatex();
	lat->SetNDC();
	lat->SetTextSize(0.038);

	//int Position = 5;

	gStyle->SetOptStat(0);
	TCanvas * c = new TCanvas("c","c",600,600);
	c->SetLeftMargin(0.12);
	c->SetBottomMargin(0.12);	
	c->cd();

	

	TFile * finxQ2 = new TFile("HisFiles/xQ2SaveHis.root");
	finxQ2->cd();

	TH1D * xQ2Final = (TH1D *) finxQ2->Get("xQ2Final");

	TGraph * g1 = (TGraph *)  finxQ2->Get("g1");
	TGraph * g2 = (TGraph *)  finxQ2->Get("g2");
	TGraph * g3 = (TGraph *)  finxQ2->Get("g3");


	double level[1] = {120};
	xQ2Final->SetContour(1, level);

	xQ2Final->SetLineColor(1);
	xQ2Final->SetLineWidth(3);

	g1->SetLineWidth(3);
	g2->SetLineWidth(3);
	g3->SetLineWidth(3);
	
	//xQ2Final->Draw("COLZ");      // base heatmap
	xQ2Final->Draw("CONT3 SAME"); 
	

	g1->Draw("LSAME");
	g2->Draw("LSAME");
	g3->Draw("LSAME");


	TLegend * leg = new TLegend(0.14,0.50,0.45,0.75,NULL,"brNDC");
	leg->SetBorderSize(0);
	leg->SetTextSize(0.034);
	leg->SetTextFont(42);
	leg->SetFillStyle(0);
	leg->SetLineWidth(1);
	leg->AddEntry(xQ2Final,"CLAS12 Data","L");
	leg->AddEntry(g1,"CLAS6 Data","L");

	leg->Draw("SAME");

	c->SaveAs("Plots/DirectComp/xQ2.png");


	

	TFile * finQ2W = new TFile("HisFiles/Q2WSaveHis.root");
	finQ2W->cd();


	TH1D * Q2WSignal = (TH1D *) finQ2W->Get("Q2WSignal");

	TGraph * Newg1 = (TGraph *)  finQ2W->Get("g1");
	TGraph * Newg2 = (TGraph *)  finQ2W->Get("g2");
	TGraph * Newg3 = (TGraph *)  finQ2W->Get("g3");

	double level2[1] = {12};

	Q2WSignal->SetContour(1, level2);

	Q2WSignal->SetLineColor(1);
	Q2WSignal->SetLineWidth(3);

	Newg1->SetLineWidth(3);
	Newg2->SetLineWidth(3);
	Newg3->SetLineWidth(3);
	
	//xQ2Final->Draw("COLZ");      // base heatmap
	Q2WSignal->Draw("CONT3"); 
	

	Newg1->Draw("LSAME");
	Newg2->Draw("LSAME");
	Newg3->Draw("LSAME");

	c->SaveAs("Plots/DirectComp/Q2W.png");

}
