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



void Yield1D(int Opt){

	const int CutTypes = 4;

	TString CutLevel[CutTypes] = {"Loose","Normal","Tight","LowBkgd"};
	float ProtonCut[CutTypes] = {0.3,0.2,0.1,0.03};
	float PionCut[CutTypes] = {0.02,0.01,0.005,0.0025};
	float PiZeroWidth[CutTypes] = {0.04,0.025,0.010,0.005};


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




	TF1 * OmegaPeak = new TF1("OmegaPeak","([0]/(TMath::Sqrt(2 * TMath::Pi()) * [2])) * TMath::Exp(-(x-[1])*(x-[1])/(2 * [2] * [2]))+ [3] + [4] * x + [5] * x * x",0.65,0.95);
	OmegaPeak->SetParLimits(0,0,100);
	OmegaPeak->SetParLimits(1,0.765,0.795);
	OmegaPeak->SetParLimits(2,0.02,0.06);
	OmegaPeak->SetParLimits(3,0,100);
	OmegaPeak->SetParLimits(4,-1000,-10);
	OmegaPeak->SetParLimits(5,1,100);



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


	const int NPlots = 2;
	const int NBins = 18;

	float YieldMax[NPlots] = {100,100};

	int HelicityCut[NPlots] = {1,-1};

	float Min[NPlots] = {0,0};
	float Max[NPlots] = {2 * TMath::Pi(),2 *TMath::Pi()};
	float Steps[NPlots];

	for(int p = 0; p < NPlots; p++){

		Steps[p] = (Max[p] - Min[p])/NBins;

	}


	TString Name[NPlots] = {"Beam Helicity +1","Beam Helicity +1"};
	TString xAxis[NPlots] = {"#phi (Rad)","#phi (Rad)"};
	TString SaveName[NPlots] = {"HelicityPlus","HelicityMinus"};
	TString TitleName[NPlots] = {"Helicity_Plus: #phi","Helicity_Minus: #phi"};

	TH1D * OmegaMassHis[NPlots][NBins];
	


	const int NHisBins = 50;

	for(int p = 0; p < NPlots; p++){

		for(int q = 0; q < NBins; q++){

			float BinLow = q * Steps[p] + Min[p];
			float BinHigh = (q+1) * Steps[p] + Min[p];

			OmegaMassHis[p][q] = new TH1D(Form("OmegaMass_%d_%d",p,q),"",NHisBins,0.5,1.2);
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


	float xCut = 1;
	float Q2Cut = 2.0;
	float WCut = 2.3;
	float tCut = 7;




	int NEvents = OmegaTree->GetEntries();

	for(int i = 0; i < NEvents; i++){

		if(i%1000000 == 0) cout << "i = " << i << endl;

		OmegaTree->GetEntry(i);

		if((Type < 2 && abs(PiZeroMass - 0.135) <  PiZeroWidth[Opt] && abs(MX2 - 0.938 * 0.938) < ProtonCut[Opt] ) || ( Type > 1 && abs(PiZeroMass - 0.135) <  PiZeroWidth[Opt] &&  abs(MX2 - 0.139 * 0.139) < PionCut[Opt])){

			//if(Type != 0) continue;


			float Var[NPlots] = {Phi,Phi}; 

			for(int p = 0; p < NPlots; p++){
				//		cout << "Helicity = " << Helicity << endl;

				if(Helicity == HelicityCut[p] && x < xCut && Q2 > 0 && W_Leptonic > WCut && t < tCut && t > 0){

					int PhiIndex = int((Var[p] - Min[p])/Steps[p]);
					if(PhiIndex > -1 && PhiIndex < NBins) OmegaMassHis[p][PhiIndex]->Fill(OmegaMass);

				}

			}

		}



	}




	TH1D * BSA = new TH1D("BSA","",NBins,Min[0],Max[0]);
	BSA->GetYaxis()->SetTitle("N_{#omega}^{+} - N_{#omega}^{-}/N_{#omega}^{+} + N_{#omega}^{-}");
	BSA->GetXaxis()->SetTitle("#phi (Rad)");
	BSA->SetTitle("#omega(782) Beam Spin Asymmetry (Raw)");
	BSA->GetXaxis()->CenterTitle();
	BSA->GetYaxis()->CenterTitle();
	BSA->GetYaxis()->SetTitleOffset(1.6);
	BSA->GetXaxis()->SetTitleOffset(1.5);
	BSA->SetMarkerStyle(20);
	BSA->SetMarkerColor(1);
	BSA->SetMarkerSize(1);
	BSA->SetLineColor(1);


	float Yield[NPlots][NBins];


	float YieldErr[NPlots][NBins];

	float Total;
	float Diff;
	float TotalErr;
	float DiffErr;

	float Asym;
	float AstmErr;
	float AsymErr;


	TFile * fout = new TFile(Form("HisOut/%sHistos.root",CutLevel[Opt].Data()),"RECREATE");
	fout->cd();


	for(int p = 0; p < NPlots; p++){

		for(int q = 0; q < NBins; q++){


			OmegaMassHis[p][q]->Write();

		}
	}


	fout->Write();
	fout->Close();



	for(int p = 0; p < NPlots; p++){

		for(int q = 0; q < NBins; q++){

			int All = OmegaMassHis[p][q]->Integral();


			if(All <1) continue;

			OmegaMassHis[p][q]->Draw("ep");
			OmegaMassHis[p][q]->Fit(OmegaPeak,"R");
			OmegaMassHis[p][q]->Draw("ep");
			OmegaPeak->Draw("SAME");



			float wPeak = OmegaPeak->GetParameter(1);
			float wPeakErr = OmegaPeak->GetParError(1);

			float wWidth = OmegaPeak->GetParameter(2);
			float wWidthErr = OmegaPeak->GetParError(2);


			float wYield = OmegaPeak->GetParameter(0)/0.7 * NHisBins;
			float wYieldErr = OmegaPeak->GetParError(0)/0.7 * NHisBins;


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

			c->SaveAs(Form("Plots/%s/Fits/%s/NBin_%d.png",CutLevel[Opt].Data(),SaveName[p].Data(),q));

			BkgdPlots[p]->SetBinContent(q+1,Bkgd);

			YieldPlots[p]->SetBinContent(q+1,wYield);
			YieldPlots[p]->SetBinError(q+1,wYieldErr);

			MeanPlots[p]->SetBinContent(q+1,wPeak);
			MeanPlots[p]->SetBinError(q+1,wPeakErr);


			WidthPlots[p]->SetBinContent(q+1,wWidth);
			WidthPlots[p]->SetBinError(q+1,wWidthErr);

			Yield[p][q] = wYield;
			YieldErr[p][q] = wYieldErr;


		}

		c->cd();

		BkgdPlots[p]->SetMinimum(0);
		BkgdPlots[p]->SetMaximum(YieldMax[p]);

		BkgdPlots[p]->Draw("ep");

		c->SaveAs(Form("Plots/%s/Summary/%s/%s_Bkgd.png",CutLevel[Opt].Data(),SaveName[p].Data(),SaveName[p].Data()));


		YieldPlots[p]->SetMinimum(0);
		YieldPlots[p]->SetMaximum(YieldMax[p]);

		YieldPlots[p]->Draw("ep");


		c->SaveAs(Form("Plots/%s/Summary/%s/%s_Yield.png",CutLevel[Opt].Data(),SaveName[p].Data(),SaveName[p].Data()));

		MeanPlots[p]->SetMinimum(0.5);
		MeanPlots[p]->SetMaximum(1.0);

		MeanPlots[p]->Draw("ep");
		c->SaveAs(Form("Plots/%s/Summary/%s/%s_Mean.png",CutLevel[Opt].Data(),SaveName[p].Data(),SaveName[p].Data()));


		WidthPlots[p]->SetMinimum(0.0);
		WidthPlots[p]->SetMaximum(0.15);

		WidthPlots[p]->Draw("ep");
		c->SaveAs(Form("Plots/%s/Summary/%s/%s_Width.png",CutLevel[Opt].Data(),SaveName[p].Data(),SaveName[p].Data()));




	}

	for(int q = 0; q < NBins; q++){


		/*
		   Diff = Yield[0][q] - Yield[1][q];
		   Total = Yield[0][q] + Yield[1][q];
		   Asym = Diff/Total;

		   AsymErr = sqrt(YieldErr[0][q] * YieldErr[0][q]/(Yield[0][q] * Yield[0][q] )  + YieldErr[1][q]  * YieldErr[1][q]/(Yield[1][q] * Yield[1][q] ) );

		   BSA->SetBinContent(q+1,Asym);
		   BSA->SetBinError(q+1,AsymErr);
		   cout << "Yield[0][q] = " << Yield[0][q] <<  "  Yield[1][q] = " << Yield[1][q] << endl;

		//cout << "q = " << q << "  Asym: " << Asym << "  Asym Error = " << AsymErr << endl;
		*/


		double Nplus  = Yield[0][q];
		double Nminus = Yield[1][q];

		double dNplus  = YieldErr[0][q];
		double dNminus = YieldErr[1][q];

		Diff = Nplus - Nminus;
		Total = Nplus + Nminus;

		Asym = Diff / Total;

		AsymErr = (2.0/(Total*Total)) *
			sqrt(Nminus*Nminus*dNplus*dNplus +
					Nplus*Nplus*dNminus*dNminus);

		BSA->SetBinContent(q+1, Asym);
		BSA->SetBinError(q+1, AsymErr);
	}

	c->cd();
	BSA->SetMaximum(0.3);
	BSA->SetMinimum(-0.3);

	BSA->Draw("ep");

	lat->DrawLatex(0.5,0.85,"ep -> e'p'#omega(782)");
	lat->DrawLatex(0.5,0.80,"#omega(782) -> #pi^{+} #pi^{-}#pi^{0}");
	lat->DrawLatex(0.5,0.75,"Torus+1 (Part of Data)");
	lat->DrawLatex(0.5,0.70,Form("W > %.1f and Q^{2} > %.1f GeV",WCut,Q2Cut));
	lat->DrawLatex(0.5,0.65,Form("t < %.1f GeV^2",tCut));


	c->SaveAs(Form("Plots/%s/Final/Omega_BSA.png",CutLevel[Opt].Data()));

	TFile * foutBSA = new TFile(Form("OutRoot/ZZ/BSA_%s.root",CutLevel[Opt].Data()),"RECREATE");
	foutBSA->cd();


	BSA->Write();

	foutBSA->Write();

	foutBSA->Close();


}
