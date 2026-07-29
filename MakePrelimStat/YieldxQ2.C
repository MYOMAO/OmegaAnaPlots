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



void YieldxQ2(){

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

	const int NBins2DX = 27;
	const int NBins2DY = 26;


	float Q2Min = 0;
	float Q2Max = 10;
	float xMax = 1.0;
	float xMin = 0.0;

	float Q2Range[NBins2DY+1] = {0,0.005,0.01,0.02,0.05,0.1,0.2,0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.2,1.5,2.0,2.25,2.5,2.75,3.0,3.5,4.0,4.5,5.0,6.5,8.0};
	float xRange[NBins2DX+1] = {0,0.0005,0.001,0.002,0.004,0.005,0.006,0.007,0.008,0.009,0.01,0.012,0.015,0.02,0.03,0.05,0.10,0.133,0.167,0.2,0.25,0.3,0.35,0.4,0.6,0.7,0.8,1.0};

	//float XStep = (xMax - xMin)/NBins2DX;
	//float YStep = (Q2Max - Q2Min)/NBins2DY;


	TH2D * YieldPlotsxQ2 = new TH2D("xQ2Final","",NBins2DX,xRange,NBins2DY,Q2Range);
	YieldPlotsxQ2->GetXaxis()->SetTitle("#it{x}_{B}");
	YieldPlotsxQ2->GetYaxis()->SetTitle("Q^{2} (GeV^{2})");
	YieldPlotsxQ2->SetTitle("#omega(782) Yield vs x and Q^{2} 2D Plot");
	YieldPlotsxQ2->GetXaxis()->CenterTitle();
	YieldPlotsxQ2->GetYaxis()->CenterTitle();
	YieldPlotsxQ2->GetXaxis()->SetTitleOffset(1.3);
	YieldPlotsxQ2->GetYaxis()->SetTitleOffset(1.3);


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
	cout << "Pass 2.5" << endl;

	TH1D * OmegaMassHis2D[NBins2DX][NBins2DY];
	cout << "Pass 2.6" << endl;

	for(int p = 0; p < NBins2DX; p++){

		for(int q = 0; q < NBins2DY; q++){


			//cout << "p = " << p << "   q = " << q << endl;

			OmegaMassHis2D[p][q] = new TH1D(Form("OmegaMassHis2D_%d_%d",p,q),"",100,0.5,1.2);
			OmegaMassHis2D[p][q]->GetXaxis()->SetTitle("m_{#pi^{0}#pi^{+}#pi^{-}} (GeV/c^{2})");
			OmegaMassHis2D[p][q]->GetYaxis()->SetTitle("Number of Events");
			OmegaMassHis2D[p][q]->SetTitle(Form("%.3f < x < %.3f and %.3f < Q^{2} < %.3f",xRange[p],xRange[p+1],Q2Range[q],Q2Range[q+1]));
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

		int XIndex = -1;
		int Q2Index = -1;

		


		for(int p = 0; p < NBins2DX; p++){

			if(x > xRange[p] && x < xRange[p+1] ) XIndex = p;

		}

		for(int q = 0; q < NBins2DY; q++){

			if(Q2 > Q2Range[q] && Q2 < Q2Range[q+1] ) Q2Index = q;

		}

		//cout << "XIndex = " << XIndex << "  x = " << x << endl;
		//cout << "Q2Index = " << Q2Index << "  Q2 = " << Q2 << endl;



		if(XIndex > -1 && Q2Index > -1) OmegaMassHis2D[XIndex][Q2Index]->Fill(OmegaMass);


	}


	OmegaPeak->SetParLimits(4,-100,100);

	for(int p = 0; p < NBins2DX; p++){

		for(int q = 0; q < NBins2DY; q++){

			int All = OmegaMassHis2D[p][q]->Integral();

			//cout << "All = " << endl;

			if(All < 100 || W_Leptonic < 2.2) continue;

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

			c->SaveAs(Form("Plots/2DFits/X_%d_Q2_%d.png",p,q));


			BkgdPlotsxQ2->SetBinContent(p+1,q+1,Bkgd);

			YieldPlotsxQ2->SetBinContent(p+1,q+1,wYield);
			YieldPlotsxQ2->SetBinError(p+1,q+1,wYieldErr);

			MeanPlotsxQ2->SetBinContent(p+1,q+1,wPeak);
			MeanPlotsxQ2->SetBinError(p+1,q+1,wPeakErr);

			WidthPlotsxQ2->SetBinContent(p+1,q+1,wWidth);
			WidthPlotsxQ2->SetBinError(p+1,q+1,wWidthErr);


		}

	}

	c->cd();

	BkgdPlotsxQ2->Draw("COLZ");
	c->SaveAs("Plots/xQ2/Bkgd.png");

	YieldPlotsxQ2->Draw("COLZ");
	lat->DrawLatex(0.60,0.30,"W > 2.2 GeV");

	c->SaveAs("Plots/xQ2/Yield.png");
	

	MeanPlotsxQ2->Draw("COLZ");
	c->SaveAs("Plots/xQ2/Mean.png");

	WidthPlotsxQ2->Draw("COLZ");
	c->SaveAs("Plots/xQ2/Width.png");

	YieldPlotsxQ2->Draw("COLZ");
	c->SetLogz();
	c->SaveAs("Plots/xQ2/YieldLog.png");


	TCanvas * c2 = new TCanvas("c2","c2",600,600);
	c2->cd();

	//Draw the circle from CLAS 6 Data Coverage
	YieldPlotsxQ2->Draw("COLZ");

	/*
	//Piece 1
	double xc = 0.837933;
	double yc = 1.170232;
	double r  = 0.714512;

	const int N = 200;

	int init = 50;
	int end = 150;

	TGraph *g = new TGraph(N);

	for (int i = init; i < end; i++) {
	double t = 2 * TMath::Pi() * i / N;
	double x = xc + r * cos(t);
	double y = yc + r * sin(t);
	g->SetPoint(i, x, y);
	}

	g->SetTitle("Circle fit;X;Y");
	g->SetLineColor(kMagenta);
	g->SetLineWidth(2);

	g->Draw("LSAME");
	*/



	/*
	//Piece 2

	double xc2 = 38.7;
	double yc2 = 6.49;
	double r2  = 40.0;

	const int N2 = 200;

	int init2 = 50;
	int end2 = 150;

	TGraph *g2 = new TGraph(N);

	for (int i = init2; i < end2; i++) {
	double t = 2 * TMath::Pi() * i / N2;
	double x = xc2 + r2 * cos(t);
	double y = yc2 + r2 * sin(t);
	g2->SetPoint(i, x, y);
	}

	g2->SetTitle("Circle fit;X;Y");
	g2->SetLineColor(kMagenta);
	g2->SetLineWidth(2);

	g2->Draw("LSAME");


	//Piece 3

	double xc3 = 38.7;
	double yc3 = 6.49;
	double r3  = 40.0;

	const int N3 = 200;

	int init3 = 50;
	int end3 = 150;

	TGraph *g3 = new TGraph(N);

	for (int i = init3; i < end3; i++) {
	double t = 2 * TMath::Pi() * i / N3;
	double x = xc3 + r3 * cos(t);
	double y = yc3 + r3 * sin(t);
	g3->SetPoint(i, x, y);
	}

	g3->SetTitle("Circle fit;X;Y");
	g3->SetLineColor(kMagenta);
	g3->SetLineWidth(2);

	g3->Draw("LSAME");
	*/


	// Create a TGraph with your points
	const int N1 = 19;

	double xpos1[N1] = {
		0.15224963715529752,
		0.1705370101596517,
		0.18621190130624096,
		0.1992743105950653,
		0.21582002902757622,
		0.23149492017416548,
		0.24455732946298983,
		0.25587808417997104,
		0.26981132075471703,
		0.2872278664731496,
		0.30029027576197387,
		0.31509433962264155,
		0.3298984034833091,
		0.3455732946298984,
		0.36211901306240935,
		0.3769230769230769,
		0.39433962264150946,
		0.4134978229317853,
		0.432656023222061
	};

	double ypos1[N1] = {
		1.328611898016998,
		1.3852691218130317,
		1.4192634560906523,
		1.4419263456090663,
		1.4985835694051,
		1.5325779036827196,
		1.5552407932011336,
		1.5779036827195476,
		1.5892351274787542,
		1.6232294617563747,
		1.6458923512747887,
		1.6572237960339953,
		1.668555240793201,
		1.691218130311615,
		1.713881019830029,
		1.7252124645892364,
		1.759206798866856,
		1.759206798866856,
		1.759206798866856
	};


	double tpos1[N1];
	double Wpos1[N1];

	for(int i = 0; i < N1; i++){

		Wpos1[i] = 	ProtonMass * ProtonMass + ypos1[i] * ypos1[i]/xpos1[i] * (1 - xpos1[i]);

	}

	TGraph *g1 = new TGraph(N1, xpos1, ypos1);
	g1->SetName("g1");
	g1->SetTitle("g1");

	// Line only (no markers)
	g1->SetLineColor(kMagenta);
	g1->SetLineWidth(2);
	g1->SetMarkerSize(0);

	// Draw on top of an existing plot
	g1->Draw("LSAME");

	//Section 2

	const int N2 = 48;

	double xpos2[N2] = {
		0.432656023222061,
		0.432656023222061,
		0.4457184325108854,
		0.4570391872278665,
		0.4657474600870828,
		0.47532656023222064,
		0.4849056603773585,
		0.4918722786647316,
		0.5005805515239478,
		0.5066763425253992,
		0.5119013062409289,
		0.5179970972423803,
		0.5240928882438317,
		0.5310595065312047,
		0.5388969521044994,
		0.5476052249637156,
		0.5510885341074021,
		0.5571843251088535,
		0.5641509433962265,
		0.5719883889695211,
		0.5798258345428158,
		0.5850507982583455,
		0.5928882438316401,
		0.5998548621190132,
		0.6068214804063861,
		0.6137880986937592,
		0.6181422351233673,
		0.6242380261248187,
		0.627721335268505,
		0.6346879535558781,
		0.639912917271408,
		0.6460087082728594,
		0.6503628447024674,
		0.6538461538461539,
		0.6582002902757621,
		0.6642960812772134,
		0.6686502177068214,
		0.6730043541364297,
		0.6764876632801162,
		0.6799709724238027,
		0.6886792452830189,
		0.6912917271407838,
		0.6939042089985487,
		0.6991291727140785,
		0.7034833091436865,
		0.7043541364296082,
		0.7104499274310596,
		0.713933236574746
	};

	double ypos2[N2] = {
		1.759206798866856,
		1.774647887323944,
		1.830985915492958,
		1.9211267605633804,
		1.9887323943661972,
		2.0676056338028177,
		2.1577464788732392,
		2.236619718309859,
		2.326760563380282,
		2.394366197183098,
		2.43943661971831,
		2.4957746478873233,
		2.5859154929577466,
		2.6535211267605643,
		2.7098591549295774,
		2.8,
		2.8676056338028166,
		2.9464788732394362,
		3.0366197183098587,
		3.1380281690140848,
		3.2169014084507044,
		3.284507042253521,
		3.363380281690141,
		3.4422535211267604,
		3.5436619718309856,
		3.6563380281690145,
		3.7577464788732398,
		3.847887323943662,
		3.9380281690140846,
		4.028169014084507,
		4.118309859154929,
		4.19718309859155,
		4.321126760563381,
		4.3887323943661976,
		4.47887323943662,
		4.580281690140845,
		4.68169014084507,
		4.771830985915493,
		4.850704225352112,
		4.952112676056338,
		5.087323943661972,
		5.188732394366198,
		5.2901408450704235,
		5.4028169014084515,
		5.504225352112677,
		5.594366197183099,
		5.729577464788733,
		5.876056338028169
	};



	TGraph *g2 = new TGraph(N2, xpos2, ypos2);
	g2->SetName("g2");
	g2->SetTitle("g2");

	// Line only (no markers)
	g2->SetLineColor(kMagenta);
	g2->SetLineWidth(2);
	g2->SetMarkerSize(0);

	// Draw on top of an existing plot
	g2->Draw("LSAME");


	//Section 3

	const int N3 = 63;

	double xpos3[N3] = {
	0.15224963715529752,
	0.14789550072568944,
    0.15834542815674893,
    0.16444121915820029,
    0.17314949201741656,
    0.18011611030478955,
    0.18969521044992746,
    0.19840348330914367,
    0.20537010159651672,
    0.21407837445573294,
    0.2227866473149492,
    0.23062409288824384,
    0.24194484760522497,
    0.2506531204644412,
    0.2567489114658926,
    0.2628447024673439,
    0.2724238026124819,
    0.2828737300435413,
    0.28984034833091443,
    0.29593613933236573,
    0.30116110304789556,
    0.3107402031930334,
    0.3185776487663281,
    0.3246734397677794,
    0.33425253991291737,
    0.3438316400580551,
    0.3525399129172714,
    0.36037735849056607,
    0.3734397677793905,
    0.38214804063860675,
    0.3934687953555879,
    0.40304789550072573,
    0.4100145137880987,
    0.42307692307692313,
    0.4361393323657474,
    0.4448476052249638,
    0.45616835994194493,
    0.46748911465892595,
    0.48142235123367205,
    0.4910014513788099,
    0.5031930333817127,
    0.5153846153846154,
    0.5249637155297533,
    0.532801161103048,
    0.5423802612481858,
    0.5519593613933237,
    0.5641509433962265,
    0.574600870827286,
    0.5885341074020319,
    0.602467343976778,
    0.6111756168359943,
    0.6190130624092889,
    0.6303338171262701,
    0.6346879535558781,
    0.6433962264150943,
    0.6529753265602322,
    0.660812772133527,
    0.6686502177068214,
    0.6773584905660379,
    0.6869375907111758,
    0.6956458635703919,
    0.7034833091436865,
    0.7165457184325109
	};

	double ypos3[N3] = {
		1.328611898016998,
		   1.4478873239436618,
    1.492957746478873,
    1.5718309859154926,
    1.661971830985916,
    1.7295774647887319,
    1.830985915492958,
    1.8760563380281692,
    1.9887323943661972,
    2.0676056338028177,
    2.1239436619718317,
    2.2140845070422532,
    2.3042253521126765,
    2.394366197183098,
    2.450704225352113,
    2.507042253521127,
    2.5971830985915494,
    2.6985915492957746,
    2.777464788732394,
    2.8225352112676054,
    2.901408450704226,
    2.9690140845070427,
    3.025352112676056,
    3.1042253521126764,
    3.183098591549296,
    3.250704225352113,
    3.3295774647887324,
    3.419718309859155,
    3.532394366197183,
    3.633802816901408,
    3.7239436619718314,
    3.825352112676056,
    3.915492957746479,
    3.9830985915492962,
    4.095774647887325,
    4.185915492957747,
    4.264788732394367,
    4.366197183098592,
    4.445070422535212,
    4.512676056338028,
    4.625352112676056,
    4.704225352112676,
    4.771830985915493,
    4.850704225352112,
    4.8957746478873245,
    4.952112676056338,
    5.030985915492957,
    5.109859154929577,
    5.211267605633803,
    5.256338028169014,
    5.323943661971831,
    5.4028169014084515,
    5.4591549295774655,
    5.538028169014085,
    5.594366197183099,
    5.616901408450705,
    5.63943661971831,
    5.695774647887324,
    5.763380281690141,
    5.830985915492958,
    5.842253521126761,
    5.876056338028169,
    5.92112676056338
	};



	TGraph *g3 = new TGraph(N3, xpos3, ypos3);
	g3->SetName("g3");
	g3->SetTitle("g3");


	// Line only (no markers)
	g3->SetLineColor(kMagenta);
	g3->SetLineWidth(2);
	g3->SetMarkerSize(0);

	// Draw on top of an existing plot
	g3->Draw("LSAME");

	c2->Update();
	c2->Modified();

	c2->SaveAs("Plots/xQ2/CLASComp.png");

	c2->cd();
	c2->SetLogz();



	const int N4 = 1;
	double xpos4[N4] = {0.20076775431861804};
	double ypos4[N4] = {0.3769470404984432};
	
	TGraph *g4 = new TGraph(N4, xpos4, ypos4); //Hall C
	g4->SetName("g4");
	g4->SetTitle("g4");
	g4->SetLineColor(kBlue);
	g4->SetLineWidth(2);
	g4->SetMarkerSize(3);
	g4->SetMarkerStyle(34);
	g4->SetMarkerColor(kBlue);


	const int N5 = 1;
	double xpos5[N5] = {0.2};
	double ypos5[N5] = {0.7881619937694699};
	double expos5[N5] = {0.1};
	double eypos5[N5] = {0.7881619937694699};

	TGraphErrors *g5 = new TGraphErrors(N5, xpos5, ypos5,expos5,eypos5); //DESY
	g5->SetName("g5");
	g5->SetTitle("g5");
	g5->SetLineColor(kBlack);
	g5->SetLineWidth(2);
	g5->SetMarkerSize(0);
	g5->SetMarkerStyle(20);
	g5->SetMarkerColor(kBlack);




	const int N6 = 1;
	double xpos6[N6] = {0.065451};
	double ypos6[N6] = {1.7975};
	double expos6[N6] = {0.025};
	double eypos6[N6] = {0.6};



	TGraphErrors *g6 = new TGraphErrors(N6, xpos6, ypos6,expos6,eypos6); //HERMES
	g6->SetName("g6");
	g6->SetTitle("g6");
	g6->SetLineColor(kBlack);
	g6->SetLineWidth(2);
	g6->SetMarkerSize(0);
	g6->SetMarkerStyle(20);
	g6->SetMarkerColor(kBlack);



	const int N7 = 1;
	double xpos7[N7] = {0.252};
	double ypos7[N7] = {2.01};
	double expos7[N7] = {0.15};
	double eypos7[N7] = {1.0};



	TGraphErrors *g7 = new TGraphErrors(N7, xpos7, ypos7,expos7,eypos7); //CORNELL
	g7->SetName("g7");
	g7->SetTitle("g7");
	g7->SetLineColor(kBlack);
	g7->SetLineWidth(2);
	g7->SetMarkerSize(0);
	g7->SetMarkerStyle(20);
	g7->SetMarkerColor(kBlack);



	const int N8 = 2;
	double xpos8[N8] = {0.2861804222648753,0.3763915547024952};
	double ypos8[N8] = {1.5607476635514024,2.445482866043614};

	TGraph *g8 = new TGraph(N8, xpos8, ypos8); //CORNELL
	g8->SetName("g8");
	g8->SetTitle("g8");
	g8->SetLineWidth(2);
	g8->SetMarkerSize(3);
	g8->SetMarkerStyle(33);
	g8->SetMarkerColor(kGray);


	YieldPlotsxQ2->Draw("COLZ");
	g1->Draw("LSAME");
	g2->Draw("LSAME");
	g3->Draw("LSAME");
	g4->Draw("PSAME");
	g5->Draw("LSAME");
	g6->Draw("LSAME");
	g7->Draw("LSAME");
	g8->Draw("PSAME");


	c2->Update();
	c2->Modified();

	lat->DrawLatex(0.60,0.30,"W > 2.2 GeV");

	c2->SaveAs("Plots/xQ2/CLASCompLog.png");

	TFile * fout = new TFile("HisFiles/xQ2SaveHis.root","RECREATE");
	fout->cd();
	YieldPlotsxQ2->Write();
	g1->Write();
	g2->Write();
	g3->Write();
	
	fout->Close();



}
