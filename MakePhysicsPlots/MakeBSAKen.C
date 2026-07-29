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



void MakeBSAKen(){

	const int NPlots = 2;
	const int NBins = 18;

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
/*
	//Loose
	float NPlus[NBins] = {1734.30, 1756.39, 1860.42, 1767.18, 1640.44, 1704.87, 1634.25, 1664.57, 1886.92, 1735.66, 1634.47, 1636.83, 1429.15, 1581.41, 1682.28, 1899.91, 1934.57, 1856.29};
	float NMinus[NBins] = {1764.49,1698.20,1733.08,1511.09,1473.85,1435.02,1588.82,1827.50,1692.92,1837.58,1891.91,1766.66,1714.29,1783.45,1935.35,2066.71,2112.54,1800.84};
	float NPlusErr[NBins] = {107.26, 117.11, 113.23, 113.12, 294.45, 207.79, 180.05, 200.00, 301.85, 156.14, 96.96, 244.91, 120.09, 107.53, 154.39, 116.35, 113.14, 112.29};
	float NMinusErr[NBins] = {113.01, 105.34, 167.58, 240.56, 5.68, 484.84, 97.17, 227.77, 157.30, 95.47, 174.62, 108.79, 179.44, 110.35, 107.66, 114.67, 113.74, 117.84};
	

	//Normal
	float NPlus[NBins] = {954.38, 911.98, 1024.86, 917.89, 944.54, 935.55, 878.01, 1021.93, 1070.36, 923.11, 899.75, 884.44, 894.09, 868.61, 1052.78, 1012.58, 1047.77, 960.48};
	float NMinus[NBins] = {901.70, 924.89, 937.00, 840.12, 793.63, 801.01, 850.23, 973.20, 981.46, 1013.74, 1058.81, 1019.13, 969.81, 934.34, 1013.65, 1118.35, 1145.35, 1028.79};
	float NPlusErr[NBins] = {100.25, 69.32, 307.16, 103.64, 137.55, 0.00, 69.33, 100.19, 98.54, 89.95, 69.82, 117.94, 115.73, 85.13, 94.73, 143.15, 118.42, 96.82};
	float NMinusErr[NBins] = {112.00, 39.36, 187.02, 77.50, 8.52, 364.79, 89.36, 74.65, 92.87, 86.54, 102.08, 78.44, 170.05, 113.64, 103.86, 134.57, 112.05, 116.14};



	//Tight
	float NPlus[NBins] = {293.87, 280.16, 332.81, 272.02, 298.03, 318.30, 272.90, 298.26, 330.91, 284.29, 308.19, 287.22, 279.36, 260.40, 352.22, 312.32, 295.09, 319.81};
	float NMinus[NBins] = {281.65, 317.97, 286.67, 275.80, 236.50, 252.19, 282.20, 305.10, 312.69, 327.68, 319.47, 334.56, 332.03, 324.15, 319.54, 329.48, 352.44, 319.06};
	float NPlusErr[NBins] = {36.19, 48.25, 48.58, 43.31, 71.52, 98.95, 54.49, 59.40, 44.67, 37.80, 123.90, 42.85, 61.24, 82.93, 89.71, 47.96, 54.20, 116.26};
	float NMinusErr[NBins] = {64.24, 46.27, 79.25, 76.60, 36.70, 89.11, 31.29, 55.25, 10.24, 49.11, 68.62, 45.82, 79.75, 72.71, 60.72, 89.15, 52.86, 55.56};
*/
	//Low Bkgd
	float NPlus[NBins] = {77.08, 67.34, 101.08, 76.32, 90.67, 67.44, 69.09, 63.50, 75.90, 73.80, 59.06, 83.96, 53.95, 76.68, 86.58, 81.68, 74.25, 90.35};
	float NMinus[NBins] = {66.07, 87.07, 81.72, 85.07, 71.08, 70.85, 60.41, 74.05, 85.81, 80.50, 72.48, 87.79, 64.92, 98.35, 101.40, 88.07, 99.51, 73.59};
	float NPlusErr[NBins] = {15.10, 19.84, 33.08, 26.26, 21.30, 19.81, 19.47, 19.54, 22.76, 18.35, 18.64, 39.13, 20.03, 25.12, 23.23, 24.18, 29.43, 23.19};
	float NMinusErr[NBins] = {23.30, 21.36, 35.49, 22.07, 48.93, 25.00, 15.68, 101.82, 160.04, 18.09, 7.43, 21.67, 28.92, 7.30, 28.79, 15.49, 21.30, 21.55};
	



	for(int i = 0; i < NBins; i++){


		double Np = NPlus[i];
		double Nm = NMinus[i];

		double Total = Np + Nm;
		double Diff  = Np - Nm;

		double Asym = Diff / Total;

		double dNp = NPlusErr[i];
		double dNm = NMinusErr[i];


		//double AsymErr = 2.0 * sqrt(Np*Nm) / pow(Total,1.5);
		double AsymErr = 2.0 * sqrt( Nm*Nm*dNp*dNp + Np*Np*dNm*dNm ) / (Total*Total);

		BSA->SetBinContent(i+1, Asym);
		BSA->SetBinError(i+1, AsymErr);
	}


	TFile * foutBSA = new TFile("OutRoot/Ken/BSA_LowBkgd.root","RECREATE");
	foutBSA->cd();


	BSA->Write();

	foutBSA->Write();

	foutBSA->Close();







}
