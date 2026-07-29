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



void YieldtW(){

	cout << "Pass 0" << endl;


	gStyle->SetPalette(kRainBow);



	TLatex *lat = new TLatex();
	lat->SetNDC();
	lat->SetTextSize(0.038);

	//int Position = 5;

	gStyle->SetOptStat(0);
	TCanvas * c = new TCanvas("c","c",600,600);
	c->SetLeftMargin(0.12);
	c->SetBottomMargin(0.12);	
	c->SetRightMargin(0.12);	

	c->cd();


	float ProtonMass = 0.938;
	float OmegaPDGMass = 0.782;
	float SignalWidth = 0.1;
	float UpperLimit = OmegaPDGMass + SignalWidth;
	float LowerLimit = OmegaPDGMass - SignalWidth;

	float x;
	float Q2;
	float W_Leptonic;
	float W_Hadronic;
	float Phi;
	float t;
	float OmegaMass;


	TF1 * OmegaPeak = new TF1("OmegaPeak","([0]/(TMath::Sqrt(2 * TMath::Pi()) * [2])) * TMath::Exp(-(x-[1])*(x-[1])/(2 * [2] * [2]))+ [3] + [4] * x + [5] * x * x",0.60,1.10);
	OmegaPeak->SetParLimits(0,0,1000);
	OmegaPeak->SetParLimits(1,0.760,0.80);
	OmegaPeak->SetParLimits(2,0.016,0.03);
	OmegaPeak->SetParLimits(3,0,1000);
	OmegaPeak->SetParLimits(4,-5000,-100);
	OmegaPeak->SetParLimits(5,5,1000);



	TLine * WLine = new TLine(2.2,0,2.2,3000);
	WLine->SetLineWidth(2);
	WLine->SetLineStyle(2);
	WLine->SetLineColor(2);

	const int NBins2DX = 20;
//	const int NBins2DY = 20;
	const int NBins2DY = 20;


	float Q2Min = 0;
	float Q2Max = 10;
	float xMax = 1.0;
	float xMin = 0.0;

//	float WRange[NBins2DY+1] = {1.7,1.8,1.9,1.95,2.0,2.05,2.1,2.15,2.2,2.25,2.3,2.4,2.45,2.5,2.75,3.0,3.25,3.5,3.75,4.0,5.0};
	float tRange[NBins2DX+1] = {0,0.005,0.01,0.02,0.05,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.5,2.0,2.5,3.0,4.0,8.0};
	float WRange[NBins2DY+1] = {1.7,1.8,1.9,1.95,2.0,2.05,2.1,2.15,2.2,2.25,2.3,2.4,2.45,2.5,2.75,3.0,3.25,3.5,3.75,4.0,5.0};

	//float XStep = (xMax - xMin)/NBins2DX;
	//float YStep = (Q2Max - Q2Min)/NBins2DY;


	TH2D * YieldPlotstW = new TH2D("tWSignal","",NBins2DX,tRange,NBins2DY,WRange);
	YieldPlotstW->GetXaxis()->SetTitle("t (GeV^{2})");
	YieldPlotstW->GetYaxis()->SetTitle("W (GeV)");
	YieldPlotstW->SetTitle("#omega(782) Yield vs x and Q^{2} 2D Plot");
	YieldPlotstW->GetXaxis()->CenterTitle();
	YieldPlotstW->GetYaxis()->CenterTitle();
	YieldPlotstW->GetXaxis()->SetTitleOffset(1.3);
	YieldPlotstW->GetYaxis()->SetTitleOffset(1.3);

	TH2D * BkgdPlotstW = new TH2D("tWBkgd","",NBins2DX,xMin,xMax,NBins2DY,Q2Min,Q2Max);
	BkgdPlotstW->GetXaxis()->SetTitle("t (GeV^{2})");
	BkgdPlotstW->GetYaxis()->SetTitle("W (GeV)");
	BkgdPlotstW->SetTitle("#omega(782) Yield vs x and Q^{2} 2D Plot");
	BkgdPlotstW->GetXaxis()->CenterTitle();
	BkgdPlotstW->GetYaxis()->CenterTitle();
	BkgdPlotstW->GetXaxis()->SetTitleOffset(1.7);
	BkgdPlotstW->GetYaxis()->SetTitleOffset(1.7);

	TH2D * MeanPlotstW = new TH2D("tWMean","",NBins2DX,xMin,xMax,NBins2DY,Q2Min,Q2Max);
	MeanPlotstW->GetXaxis()->SetTitle("t (GeV^{2})");
	MeanPlotstW->GetYaxis()->SetTitle("W (GeV)");
	MeanPlotstW->SetTitle("#omega(782) Yield vs x and Q^{2} 2D Plot");
	MeanPlotstW->GetXaxis()->CenterTitle();
	MeanPlotstW->GetYaxis()->CenterTitle();
	MeanPlotstW->GetXaxis()->SetTitleOffset(1.7);
	MeanPlotstW->GetYaxis()->SetTitleOffset(1.7);

	TH2D * WidthPlotstW = new TH2D("tWWidth","",NBins2DX,xMin,xMax,NBins2DY,Q2Min,Q2Max);
	WidthPlotstW->GetXaxis()->SetTitle("t (GeV^{2})");
	WidthPlotstW->GetYaxis()->SetTitle("W (GeV)");
	WidthPlotstW->SetTitle("#omega(782) Yield vs x and Q^{2} 2D Plot");
	WidthPlotstW->GetXaxis()->CenterTitle();
	WidthPlotstW->GetYaxis()->CenterTitle();
	WidthPlotstW->GetXaxis()->SetTitleOffset(1.7);
	WidthPlotstW->GetYaxis()->SetTitleOffset(1.7);
	cout << "Pass 2.5" << endl;

	TH1D * OmegaMassHis2D[NBins2DX][NBins2DY];
	cout << "Pass 2.6" << endl;

	for(int p = 0; p < NBins2DX; p++){

		for(int q = 0; q < NBins2DY; q++){


			//cout << "p = " << p << "   q = " << q << endl;

			OmegaMassHis2D[p][q] = new TH1D(Form("OmegaMassHis2D_%d_%d",p,q),"",100,0.5,1.2);
			OmegaMassHis2D[p][q]->GetXaxis()->SetTitle("m_{#pi^{0}#pi^{+}#pi^{-}} (GeV/c^{2})");
			OmegaMassHis2D[p][q]->GetYaxis()->SetTitle("Number of Events");
			OmegaMassHis2D[p][q]->SetTitle(Form("%.3f < t < %.3f GeV^{2} and %.3f < W < %.3f GeV",tRange[p],tRange[p+1],WRange[q],WRange[q+1]));
			OmegaMassHis2D[p][q]->GetXaxis()->CenterTitle();
			OmegaMassHis2D[p][q]->GetYaxis()->CenterTitle();
			OmegaMassHis2D[p][q]->GetXaxis()->SetTitleOffset(1.7);
			OmegaMassHis2D[p][q]->GetYaxis()->SetTitleOffset(1.7);

			OmegaMassHis2D[p][q]->SetMarkerStyle(20);
			OmegaMassHis2D[p][q]->SetMarkerColor(1);
			OmegaMassHis2D[p][q]->SetMarkerSize(1);
			OmegaMassHis2D[p][q]->SetLineColor(1);

		}

	}

	cout << "Pass 3" << endl;

	TFile * fin = new TFile("/Users/zhaozhongshi/Desktop/TempDownload/Lamar/OmegaAna/CLAS12Omega/Ntuplizer/OutFile/Skim.root");
	fin->cd();

	TTree * OmegaTree = (TTree *) fin->Get("OmegaTree");
	OmegaTree->SetBranchAddress("x",&x);
	OmegaTree->SetBranchAddress("Q2",&Q2);
	OmegaTree->SetBranchAddress("W_Leptonic",&W_Leptonic);
	OmegaTree->SetBranchAddress("W_Hadronic",&W_Hadronic);
	OmegaTree->SetBranchAddress("Phi",&Phi);
	OmegaTree->SetBranchAddress("t",&t);
	OmegaTree->SetBranchAddress("OmegaMass",&OmegaMass);


	int NEvents = OmegaTree->GetEntries();

	for(int i = 0; i < NEvents; i++){

		if(i%1000000 == 0) cout << "i = " << i << endl;

		OmegaTree->GetEntry(i);

		int tIndex = -1;
		int WIndex = -1;


		for(int p = 0; p < NBins2DX + 1; p++){

			if(t > tRange[p] && t < tRange[p+1] ) tIndex = p;

		}

		for(int q = 0; q < NBins2DY +  1; q++){

			if(W_Leptonic > WRange[q] && W_Leptonic < WRange[q+1] ) WIndex = q;

		}

		//cout << "XIndex = " << XIndex << "  x = " << x << endl;
		//cout << "Q2Index = " << Q2Index << "  Q2 = " << Q2 << endl;



		if(tIndex > -1 && WIndex > -1) OmegaMassHis2D[tIndex][WIndex]->Fill(OmegaMass);


	}


	OmegaPeak->SetParLimits(4,-100,100);

	for(int p = 0; p < NBins2DX; p++){

		for(int q = 0; q < NBins2DY; q++){

			int All = OmegaMassHis2D[p][q]->Integral();

			//cout << "All = " << endl;

			if(All < 100) continue;

			OmegaMassHis2D[p][q]->Draw("ep");
			OmegaMassHis2D[p][q]->Fit(OmegaPeak,"R");
			OmegaMassHis2D[p][q]->Draw("ep");
			OmegaPeak->Draw("SAME");



			float wPeak = OmegaPeak->GetParameter(1);
			float wPeakErr = OmegaPeak->GetParError(1);

			float wWidth = OmegaPeak->GetParameter(2);
			float wWidthErr = OmegaPeak->GetParError(2);


			float wYield = OmegaPeak->GetParameter(0)/0.7 * 100;
			float wYieldErr = OmegaPeak->GetParError(0)/0.7 * 100;


			lat->DrawLatex(0.18,0.86,Form("Peak: %.3f GeV/c^{2}",wPeak));
			lat->DrawLatex(0.18,0.81,Form("Width: %.3f GeV/c^{2}",wWidth));
			lat->DrawLatex(0.18,0.76,Form("Yield: %.0f #pm %.0f",wYield,wYieldErr));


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

			float Bkgd = OmegaBkgd->Integral(LowerLimit,UpperLimit)/0.7 * 100;

			float Sig = wYield/Bkgd;


			int BinLow = OmegaMassHis2D[p][q]->GetXaxis()->FindBin(LowerLimit);
			int BinHigh = OmegaMassHis2D[p][q]->GetXaxis()->FindBin(UpperLimit);
			float Total = OmegaMassHis2D[p][q]->Integral(BinLow,BinHigh);


			OmegaBkgd->Draw("SAME");



			TString Signal = Form("N_{S} = %.0f GeV",wYield);
			TString Background = Form("N_{B} = %.0f GeV",Bkgd);
			//TString Significance = Form("R = N_{S}/N_{B} = %.2f GeV",Sig);

			//lat->DrawLatex(0.2,0.8, Signal.Data());
			//lat->DrawLatex(0.2,0.73, Background.Data());
			//lat->DrawLatex(0.2,0.67, Significance.Data());


			lat->DrawLatex(0.6, 0.8, Form("Width = %.3f GeV",wWidth));
			lat->DrawLatex(0.6, 0.73, Form("Peak = %.3f GeV",wPeak));

			float Ratio = (wYield + Bkgd)/Total;

			c->SaveAs(Form("Plots/tW/2DFits/t_%d_W_%d.png",p,q));

			BkgdPlotstW->SetBinContent(p+1,q+1,Bkgd);

			YieldPlotstW->SetBinContent(p+1,q+1,wYield);
			YieldPlotstW->SetBinError(p+1,q+1,wYieldErr);

			MeanPlotstW->SetBinContent(p+1,q+1,wPeak);
			MeanPlotstW->SetBinError(p+1,q+1,wPeakErr);

			WidthPlotstW->SetBinContent(p+1,q+1,wWidth);
			WidthPlotstW->SetBinError(p+1,q+1,wWidthErr);


		}

	}

	c->cd();

	BkgdPlotstW->Draw("COLZ");
	c->SaveAs("Plots/tW/Summary/SummaryBkgd.png");

	YieldPlotstW->Draw("COLZ");
	c->SaveAs("Plots/tW/Summary/SummaryYield.png");
	MeanPlotstW->Draw("COLZ");
	c->SaveAs("Plots/tW/Summary/SummaryMean.png");

	WidthPlotstW->Draw("COLZ");
	c->SaveAs("Plots/tW/Summary/SummaryWidth.png");

	YieldPlotstW->Draw("COLZ");
	c->SetLogz();
	c->SaveAs("Plots/tW/Summary/SummaryYieldLog.png");


	TCanvas * c2 = new TCanvas("c2","c2",600,600);
	c2->cd();

	//Draw the circle from CLAS 6 Data Coverage
	YieldPlotstW->Draw("COLZ");



	c2->SaveAs("Plots/tW/Comp/SummaryCLASCompLog.png");

	TFile * fout = new TFile("HisFiles/tWSaveHis.root","RECREATE");
	fout->cd();
	YieldPlotstW->Write();


	fout->Close();



}
