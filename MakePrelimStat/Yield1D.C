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



void Yield1D(){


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
	float x;
	float Q2;
	float W_Leptonic;
	float W_Hadronic;
	float Phi;
	float t;
	float OmegaMass;


	TF1 * OmegaPeak = new TF1("OmegaPeak","([0]/(TMath::Sqrt(2 * TMath::Pi()) * [2])) * TMath::Exp(-(x-[1])*(x-[1])/(2 * [2] * [2]))+ [3] + [4] * x + [5] * x * x",0.65,0.95);
	OmegaPeak->SetParLimits(0,0,1000);
	OmegaPeak->SetParLimits(1,0.760,0.80);
	OmegaPeak->SetParLimits(2,0.01,0.05);
	OmegaPeak->SetParLimits(3,0,1000);
	OmegaPeak->SetParLimits(4,-5000,-100);
	OmegaPeak->SetParLimits(5,5,1000);



	TLine * WLine = new TLine(2.2,0,2.2,8000);
	WLine->SetLineWidth(2);
	WLine->SetLineStyle(2);
	WLine->SetLineColor(2);


	TLine * Q2Line = new TLine(5.0,0,5.0,18000);
	Q2Line->SetLineWidth(2);
	Q2Line->SetLineStyle(2);
	Q2Line->SetLineColor(2);

	TLine * tLine = new TLine(2.7,1,2.7,300000);
	tLine->SetLineWidth(2);
	tLine->SetLineStyle(2);
	tLine->SetLineColor(2);


	const int NPlots = 6;
	const int NBins = 30;

	float YieldMax[NPlots] = {8000,8000,8000,18000,300000,4000};


	float Min[NPlots] = {1.5,1.5,0,0,0,0};
	float Max[NPlots] = {5,5,0.8,8,5,3.2};
	float Steps[NPlots];

	for(int p = 0; p < NPlots; p++){

		Steps[p] = (Max[p] - Min[p])/NBins;

	}


	TString Name[NPlots] = {"W Sum Hadrons","W Subtract Leptons","x","Q^2","t","#phi"};
	TString xAxis[NPlots] = {"W = #sum_{h^{i}} p_{h^{i}} (GeV)","W = |p_{e} + p_{p} - p_{e'}| (GeV)","x","Q^{2} (GeV^{2})","t (GeV^{2})","#phi (Rad)"};
	TString SaveName[NPlots] = {"WH","WL","x","Q2","t","Phi"};
	TString TitleName[NPlots] = {"W_{H}","W_{L}","x","Q^{2}","|t|","#phi"};

	TH1D * OmegaMassHis[NPlots][NBins];


	for(int p = 0; p < NPlots; p++){

		for(int q = 0; q < NBins; q++){

			float BinLow = q * Steps[p] + Min[p];
			float BinHigh = (q+1) * Steps[p] + Min[p];

			OmegaMassHis[p][q] = new TH1D(Form("OmegaMass_%d_%d",p,q),"",100,0.5,1.2);
			OmegaMassHis[p][q]->GetXaxis()->SetTitle("m_{#pi^{0}#pi^{+}#pi^{-}} (GeV/c^{2})");
			OmegaMassHis[p][q]->GetYaxis()->SetTitle("Number of Events");
			OmegaMassHis[p][q]->SetTitle(Form("%.2f < %s < %.2f",BinLow,TitleName[p].Data(),BinHigh));
			OmegaMassHis[p][q]->GetXaxis()->CenterTitle();
			OmegaMassHis[p][q]->GetYaxis()->CenterTitle();
			OmegaMassHis[p][q]->GetXaxis()->SetTitleOffset(1.7);
			OmegaMassHis[p][q]->GetYaxis()->SetTitleOffset(1.7);

			OmegaMassHis[p][q]->SetMarkerStyle(20);
			OmegaMassHis[p][q]->SetMarkerColor(1);
			OmegaMassHis[p][q]->SetMarkerSize(1);
			OmegaMassHis[p][q]->SetLineColor(1);
		}

	}



	const int NBins2DX = 10;
	const int NBins2DY = 10;


	float Q2Min = 0;
	float Q2Max = 10;
	float xMax = 1.0;
	float xMin = 0.0;

	float XStep = (xMax - xMin)/NBins2DX;
	float YStep = (Q2Max - Q2Min)/NBins2DY;


	TH2D * YieldPlotsxQ2 = new TH2D("x Q^{2} Signal","",NBins2DX,xMin,xMax,NBins2DY,Q2Min,Q2Max);
	YieldPlotsxQ2->GetXaxis()->SetTitle("#it{x}_{B}");
	YieldPlotsxQ2->GetYaxis()->SetTitle("Q^{2} (GeV^{2})");
	YieldPlotsxQ2->SetTitle("#omega(782) Yield vs x and Q^{2} 2D Plot");
	YieldPlotsxQ2->GetXaxis()->CenterTitle();
	YieldPlotsxQ2->GetYaxis()->CenterTitle();
	YieldPlotsxQ2->GetXaxis()->SetTitleOffset(1.7);
	YieldPlotsxQ2->GetYaxis()->SetTitleOffset(1.7);


	TH2D * BkgdPlotsxQ2 = new TH2D("x Q^{2} Bkgd","",NBins2DX,xMin,xMax,NBins2DY,Q2Min,Q2Max);
	BkgdPlotsxQ2->GetXaxis()->SetTitle("#it{x}_{B}");
	BkgdPlotsxQ2->GetYaxis()->SetTitle("Q^{2} (GeV^{2})");
	BkgdPlotsxQ2->SetTitle("#omega(782) Yield vs x and Q^{2} 2D Plot");
	BkgdPlotsxQ2->GetXaxis()->CenterTitle();
	BkgdPlotsxQ2->GetYaxis()->CenterTitle();
	BkgdPlotsxQ2->GetXaxis()->SetTitleOffset(1.7);
	BkgdPlotsxQ2->GetYaxis()->SetTitleOffset(1.7);

	TH2D * MeanPlotsxQ2 = new TH2D("x Q^{2} Mean","",NBins2DX,xMin,xMax,NBins2DY,Q2Min,Q2Max);
	MeanPlotsxQ2->GetXaxis()->SetTitle("#it{x}_{B}");
	MeanPlotsxQ2->GetYaxis()->SetTitle("Q^{2} (GeV^{2})");
	MeanPlotsxQ2->SetTitle("#omega(782) Yield vs x and Q^{2} 2D Plot");
	MeanPlotsxQ2->GetXaxis()->CenterTitle();
	MeanPlotsxQ2->GetYaxis()->CenterTitle();
	MeanPlotsxQ2->GetXaxis()->SetTitleOffset(1.7);
	MeanPlotsxQ2->GetYaxis()->SetTitleOffset(1.7);

	TH2D * WidthPlotsxQ2 = new TH2D("x Q^{2} Width","",NBins2DX,xMin,xMax,NBins2DY,Q2Min,Q2Max);
	WidthPlotsxQ2->GetXaxis()->SetTitle("#it{x}_{B}");
	WidthPlotsxQ2->GetYaxis()->SetTitle("Q^{2} (GeV^{2})");
	WidthPlotsxQ2->SetTitle("#omega(782) Yield vs x and Q^{2} 2D Plot");
	WidthPlotsxQ2->GetXaxis()->CenterTitle();
	WidthPlotsxQ2->GetYaxis()->CenterTitle();
	WidthPlotsxQ2->GetXaxis()->SetTitleOffset(1.7);
	WidthPlotsxQ2->GetYaxis()->SetTitleOffset(1.7);


	TH1D * YieldPlots[NPlots];
	TH1D * MeanPlots[NPlots];
	TH1D * WidthPlots[NPlots];
	TH1D * BkgdPlots[NPlots];


	for(int p = 0; p < NPlots; p++){

		BkgdPlots[p] = new TH1D(Form("%s Background",Name[p].Data()),"",NBins,Min[p],Max[p]);
		BkgdPlots[p]->GetXaxis()->SetTitle(xAxis[p].Data());
		BkgdPlots[p]->GetYaxis()->SetTitle("#omega(782) Background Raw Yields");
		BkgdPlots[p]->SetTitle(Form("%s Background Raw Yield Statistics Distribution",xAxis[p].Data()));
		BkgdPlots[p]->GetXaxis()->CenterTitle();
		BkgdPlots[p]->GetYaxis()->CenterTitle();
		BkgdPlots[p]->GetYaxis()->SetTitleOffset(1.8);
		BkgdPlots[p]->GetXaxis()->SetTitleOffset(1.6);

		BkgdPlots[p]->SetMarkerStyle(20);
		BkgdPlots[p]->SetMarkerColor(1);
		BkgdPlots[p]->SetMarkerSize(1);
		BkgdPlots[p]->SetLineColor(1);

		YieldPlots[p] = new TH1D(Form("%s Signal",Name[p].Data()),"",NBins,Min[p],Max[p]);
		YieldPlots[p]->GetXaxis()->SetTitle(xAxis[p].Data());
		YieldPlots[p]->GetYaxis()->SetTitle("#omega(782) Signal Raw Yields");
		YieldPlots[p]->SetTitle(Form("%s Signal Raw Yield Statistics Distribution",xAxis[p].Data()));
		YieldPlots[p]->GetXaxis()->CenterTitle();
		YieldPlots[p]->GetYaxis()->CenterTitle();
		YieldPlots[p]->GetYaxis()->SetTitleOffset(1.8);
		YieldPlots[p]->GetXaxis()->SetTitleOffset(1.6);

		YieldPlots[p]->SetMarkerStyle(20);
		YieldPlots[p]->SetMarkerColor(1);
		YieldPlots[p]->SetMarkerSize(1);
		YieldPlots[p]->SetLineColor(1);


		MeanPlots[p] = new TH1D(Form("%s Mean",Name[p].Data()),"",NBins,Min[p],Max[p]);
		MeanPlots[p]->GetXaxis()->SetTitle(xAxis[p].Data());
		MeanPlots[p]->GetYaxis()->SetTitle("#omega(782) Peak Mean Value (GeV)");
		MeanPlots[p]->SetTitle(Form("%s Peak Value Distribution",xAxis[p].Data()));
		MeanPlots[p]->GetXaxis()->CenterTitle();
		MeanPlots[p]->GetYaxis()->CenterTitle();
		MeanPlots[p]->GetYaxis()->SetTitleOffset(1.8);
		MeanPlots[p]->GetXaxis()->SetTitleOffset(1.6);

		MeanPlots[p]->SetMarkerStyle(20);
		MeanPlots[p]->SetMarkerColor(1);
		MeanPlots[p]->SetMarkerSize(1);
		MeanPlots[p]->SetLineColor(1);


		WidthPlots[p] = new TH1D(Form("%s Width",Name[p].Data()),"",NBins,Min[p],Max[p]);
		WidthPlots[p]->GetXaxis()->SetTitle(xAxis[p].Data());
		WidthPlots[p]->GetYaxis()->SetTitle("#omega(782) Width Value (GeV)");
		WidthPlots[p]->SetTitle(Form("%s Width Value Distribution",xAxis[p].Data()));
		WidthPlots[p]->GetXaxis()->CenterTitle();
		WidthPlots[p]->GetYaxis()->CenterTitle();
		WidthPlots[p]->GetYaxis()->SetTitleOffset(1.8);
		WidthPlots[p]->GetYaxis()->SetTitleOffset(1.6);

		WidthPlots[p]->SetMarkerStyle(20);
		WidthPlots[p]->SetMarkerColor(1);
		WidthPlots[p]->SetMarkerSize(1);
		WidthPlots[p]->SetLineColor(1);


	}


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

		float Var[NPlots] = {W_Hadronic,W_Leptonic, x,Q2,t,Phi}; 

		for(int p = 0; p < NPlots; p++){

			int QIndex = int((Var[p] - Min[p])/Steps[p]);


			if(QIndex > -1 && QIndex < NBins) OmegaMassHis[p][QIndex]->Fill(OmegaMass);

		}




	}





	for(int p = 0; p < NPlots; p++){

		for(int q = 0; q < NBins; q++){

			int All = OmegaMassHis[p][q]->Integral();


			if(All < 100) continue;

			OmegaMassHis[p][q]->Draw("ep");
			OmegaMassHis[p][q]->Fit(OmegaPeak,"R");
			OmegaMassHis[p][q]->Draw("ep");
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

			TF1 * OmegaBkgd = new TF1("OmegaBkgd","[0] + [1] * x + [2] * x * x",0.60,0.95);
			OmegaBkgd->SetParameter(0,BkgdP0);
			OmegaBkgd->SetParameter(1,BkgdP1);
			OmegaBkgd->SetParameter(2,BkgdP2);

			OmegaBkgd->SetLineWidth(2);
			OmegaBkgd->SetLineStyle(3);
			OmegaBkgd->SetLineColor(kBlue);

			OmegaBkgd->Draw("SAME");

			float Bkgd = OmegaBkgd->Integral(LowerLimit,UpperLimit)/0.7 * 100;

			float Sig = wYield/Bkgd;


			int BinLow = OmegaMassHis[p][q]->GetXaxis()->FindBin(LowerLimit);
			int BinHigh = OmegaMassHis[p][q]->GetXaxis()->FindBin(UpperLimit);
			float Total = OmegaMassHis[p][q]->Integral(BinLow,BinHigh);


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

			c->SaveAs(Form("Plots/Fits/%s/NBin_%d.png",SaveName[p].Data(),q));

			BkgdPlots[p]->SetBinContent(q+1,Bkgd);

			YieldPlots[p]->SetBinContent(q+1,wYield);
			YieldPlots[p]->SetBinError(q+1,wYieldErr);

			MeanPlots[p]->SetBinContent(q+1,wPeak);
			MeanPlots[p]->SetBinError(q+1,wPeakErr);


			WidthPlots[p]->SetBinContent(q+1,wWidth);
			WidthPlots[p]->SetBinError(q+1,wWidthErr);


		}

		c->cd();

		BkgdPlots[p]->SetMinimum(0);
		BkgdPlots[p]->SetMaximum(YieldMax[p]);

		BkgdPlots[p]->Draw("ep");

		c->SaveAs(Form("Plots/Summary/%s/%s_Bkgd.png",SaveName[p].Data(),SaveName[p].Data()));


		YieldPlots[p]->SetMinimum(0);
		YieldPlots[p]->SetMaximum(YieldMax[p]);

		YieldPlots[p]->Draw("ep");

		if(p < 2){

			int Bin = YieldPlots[p]->GetXaxis()->FindBin(2.2);
			float StatL = YieldPlots[p]->Integral(1,Bin);
			float StatH = YieldPlots[p]->Integral(Bin,NBins);

			WLine->Draw("SAME");
			lat->DrawLatex(0.2, 0.84, "Total #omega(782) Counts Summary");			
			lat->DrawLatex(0.2, 0.78, Form("W < 2.2 GeV: %.0f",StatL));
			lat->DrawLatex(0.2, 0.72, Form("W > 2.2 GeV: %.0f",StatH));

		}

		if(p == 3){
			int Bin = YieldPlots[p]->GetXaxis()->FindBin(5.0);
			float StatL = YieldPlots[p]->Integral(1,Bin);
			float StatH = YieldPlots[p]->Integral(Bin,NBins);

			Q2Line->Draw("SAME");
			lat->DrawLatex(0.2, 0.84, "Total #omega(782) Counts Summary");			
			lat->DrawLatex(0.2, 0.78, Form("Q^{2} < 5.0 GeV: %.0f",StatL));
			lat->DrawLatex(0.2, 0.72, Form("Q^{2} > 5.0 GeV: %.0f",StatH));

		}


		if(p == 4){

			int Bin = YieldPlots[p]->GetXaxis()->FindBin(2.7);
			float StatL = YieldPlots[p]->Integral(1,Bin);
			float StatH = YieldPlots[p]->Integral(Bin,NBins);

			Q2Line->Draw("SAME");
			lat->DrawLatex(0.2, 0.84, "Total #omega(782) Counts Summary");			
			lat->DrawLatex(0.2, 0.78, Form("|t| < 2.7 GeV^{2}: %.0f",StatL));
			lat->DrawLatex(0.2, 0.72, Form("|t| > 2,7 GeV^{2}: %.0f",StatH));

		}



		c->SaveAs(Form("Plots/Summary/%s/%s_Yield.png",SaveName[p].Data(),SaveName[p].Data()));

		MeanPlots[p]->SetMinimum(0.5);
		MeanPlots[p]->SetMaximum(1.0);

		MeanPlots[p]->Draw("ep");
		c->SaveAs(Form("Plots/Summary/%s/%s_Mean.png",SaveName[p].Data(),SaveName[p].Data()));


		WidthPlots[p]->SetMinimum(0.0);
		WidthPlots[p]->SetMaximum(0.15);

		WidthPlots[p]->Draw("ep");
		c->SaveAs(Form("Plots/Summary/%s/%s_Width.png",SaveName[p].Data(),SaveName[p].Data()));




	}


	c->SetLogy();

	YieldPlots[4]->SetMinimum(1);
	YieldPlots[4]->SetMaximum(YieldMax[4]);
	YieldPlots[4]->Draw("ep");


	int Bin = YieldPlots[4]->GetXaxis()->FindBin(2.7);
	float StatL = YieldPlots[4]->Integral(1,Bin);
	float StatH = YieldPlots[4]->Integral(Bin,NBins);
	tLine->Draw("SAME");
	lat->DrawLatex(0.2, 0.84, "Total #omega(782) Counts Summary");			
	lat->DrawLatex(0.2, 0.78, Form("|t| < 2.7 GeV^{2}: %.0f",StatL));
	lat->DrawLatex(0.2, 0.72, Form("|t| > 2,7 GeV^{2}: %.0f",StatH));

	c->SaveAs(Form("Plots/Summary/%s/%s_Yield_Log.png",SaveName[4].Data(),SaveName[4].Data()));


	YieldPlots[2]->SetMinimum(1);
	YieldPlots[2]->SetMaximum(YieldMax[4] * 100);
	YieldPlots[2]->Draw("ep");

	c->SaveAs(Form("Plots/Summary/%s/%s_x_Log.png",SaveName[4].Data(),SaveName[4].Data()));

	//

}
