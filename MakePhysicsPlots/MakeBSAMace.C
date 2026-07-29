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



void MakeBSAMace(){

	const int NPlots = 2;
	const int NBins = 12;

	float Min[NPlots] = {0,0};
	float Max[NPlots] = {2 * TMath::Pi(),2 *TMath::Pi()};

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
	

	//Poly
//	float NPlus[NBins] = {1263, 1354, 1168, 1272, 1140, 1337, 1320, 1245, 1108, 1262, 1375, 1280};
//	float NMinus[NBins] = {1329, 1191, 1238, 1018, 988, 1227, 1322, 1226, 1339, 1254, 1335, 1461};

	//Linear
	float NPlus[NBins] = {1207.02, 1295.63, 1210.39, 1350.49, 1247.37, 1434.91, 1268.79, 1195.91, 1162.32, 1306.35, 1315.5,1313.75};
	float NMinus[NBins] = {1197.32, 1218.48, 1114.08, 1111.09, 1196.81, 1398.92, 1425.51, 1335.09, 1284.74, 1293.65, 1437.53, 1398.87};

	for(int i = 0; i < NBins; i++){


		double Np = NPlus[i];
		double Nm = NMinus[i];

		double Total = Np + Nm;
		double Diff  = Np - Nm;

		double Asym = Diff / Total;

		double AsymErr = 2.0 * sqrt(Np*Nm) / pow(Total,1.5);


		BSA->SetBinContent(i+1, Asym);
		BSA->SetBinError(i+1, AsymErr);
	}


	TFile * foutBSA = new TFile("OutRoot/Mace/BSA_Poly.root","RECREATE");
	foutBSA->cd();


	BSA->Write();

	foutBSA->Write();

	foutBSA->Close();







}
