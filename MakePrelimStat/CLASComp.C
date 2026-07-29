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



void CLASComp(){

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

	TF1 * OmegaPeak = new TF1("OmegaPeak","([0]/(TMath::Sqrt(2 * TMath::Pi()) * [2])) * TMath::Exp(-(x-[1])*(x-[1])/(2 * [2] * [2]))+ [3] + [4] * x + [5] * x * x",0.65,0.95);
	OmegaPeak->SetParLimits(0,0,100000);
	OmegaPeak->SetParLimits(1,0.76,0.80);
	OmegaPeak->SetParLimits(2,0.010,0.05);
	OmegaPeak->SetParLimits(3,0,50000);
	OmegaPeak->SetParLimits(4,-100000,500);
	OmegaPeak->SetParLimits(5,1000,100000);

	OmegaPeak->SetLineColor(kRed);




	TH1D * CLAS12 = new TH1D("TotalComp","",40,0.4,1.2);
	CLAS12->GetXaxis()->SetTitle("m_{#pi^{+}#pi^{-}#pi^{0}} (GeV)");
	CLAS12->GetYaxis()->SetTitle("Events");
	CLAS12->SetTitle("Summary of #omega(782) Invariant Mass Distributions");
	CLAS12->GetXaxis()->CenterTitle();
	CLAS12->GetYaxis()->CenterTitle();
	CLAS12->GetYaxis()->SetTitleOffset(1.8);
	CLAS12->GetXaxis()->SetTitleOffset(1.6);
	CLAS12->SetMarkerSize(1);
	CLAS12->SetMarkerColor(1);
	CLAS12->SetLineColor(1);
	CLAS12->SetMarkerStyle(20);



	float OmegaMass;
	int Type;

	TFile * fin2 = new TFile("/Users/zhaozhongshi/Desktop/TempDownload/Lamar/OmegaAna/CLAS12Omega/Ntuplizer/OutFile/Skim.root");
	fin2->cd();

	TTree * OmegaTree2 = (TTree *) fin2->Get("OmegaTree");
	OmegaTree2->SetBranchAddress("OmegaMass",&OmegaMass);
	OmegaTree2->SetBranchAddress("Type",&Type);

	int NEvents2 = OmegaTree2->GetEntries();


	for(int i = 0; i < NEvents2; i++){

		if(i%100000 == 0) cout << "i = " << i << endl;


		OmegaTree2->GetEntry(i);

		CLAS12->Fill(OmegaMass);

	}










	CLAS12->Fit(OmegaPeak,"R");
	CLAS12->Draw("ep");
	OmegaPeak->Draw("SAME");



	float wPeak = OmegaPeak->GetParameter(1);
	float wPeakErr = OmegaPeak->GetParError(1);

	float wWidth = OmegaPeak->GetParameter(2);
	float wWidthErr = OmegaPeak->GetParError(2);


	float wYield = OmegaPeak->GetParameter(0)/0.8 * 40;
	float wYieldErr = OmegaPeak->GetParError(0)/0.8 * 40;



	float BkgdP0 = OmegaPeak->GetParameter(3);
	float BkgdP1 = OmegaPeak->GetParameter(4);
	float BkgdP2 = OmegaPeak->GetParameter(5);

	TF1 * OmegaBkgd = new TF1("OmegaBkgd","[0] + [1] * x + [2] * x * x",0.65,0.95);
	OmegaBkgd->SetNpx(200);

	OmegaBkgd->SetParameter(0,BkgdP0);
	OmegaBkgd->SetParameter(1,BkgdP1);
	OmegaBkgd->SetParameter(2,BkgdP2);
	OmegaBkgd->SetLineWidth(2);
	OmegaBkgd->SetLineStyle(3);
	OmegaBkgd->SetLineColor(kBlue);

	//OmegaBkgd->SetNpx(2000);

	OmegaBkgd->Draw("SAME");

	float CLAS12Stat = wYield;

	cout << "Total Yield: " << wYield << endl;

	c->SaveAs("Plots/Mass/TotalFitComp.png");

	const int N = 38;

	double xpos[N] = {0.4881720430107527, 0.5118279569892473, 0.5333333333333334, 0.5483870967741936, 0.5634408602150539, 0.5913978494623657, 0.6129032258064517, 0.6301075268817204, 0.6537634408602152, 0.6731182795698926, 0.6903225806451612, 0.7096774193548387, 0.7290322580645161, 0.7483870967741937, 0.767741935483871, 0.7913978494623657, 0.8086021505376344, 0.827956989247312, 0.8473118279569893, 0.8688172043010753, 0.8881720430107527, 0.9053763440860216, 0.9268817204301074, 0.946236559139785, 0.967741935483871, 0.9849462365591397, 1.0064516129032257, 1.0258064516129033, 1.0473118279569893, 1.0688172043010753, 1.081720430107527, 1.1053763440860216, 1.129032258064516, 1.146236559139785, 1.1655913978494625, 1.1870967741935483, 1.206451612903226, 1.2236559139784944};

	double ypos[N] = {233.41523341523498, 479.1154791154768, 970.5159705159713, 1707.6167076167076, 1707.6167076167076, 1609.336609336613, 1756.7567567567603, 2002.457002457002, 2346.4373464373493, 2592.1375921375948, 3329.238329238331, 4017.1990171990183, 5245.700245700249, 8783.783783783787, 21216.216216216217, 28194.103194103194, 17776.412776412777, 13550.368550368552, 12813.267813267812, 13009.828009828012, 13452.08845208845, 14238.32923832924, 15073.710073710074, 17285.012285012286, 18759.21375921376, 18808.353808353808, 19594.594594594593, 20872.23587223587, 21314.496314496315, 22199.017199017202, 22837.837837837837, 23378.37837837838, 24361.179361179362, 24852.579852579853, 25491.40049140049, 25835.380835380834, 26818.181818181816, 27211.30221130221};

	TGraph *CLAS6 = new TGraph(N, xpos, ypos);
	CLAS6->SetName("CLAS6");
	CLAS6->SetTitle("CLAS6");
	CLAS6->SetLineColor(kMagenta);
	CLAS6->SetMarkerSize(1);
	CLAS6->SetMarkerStyle(20);
	CLAS6->SetMarkerColor(kMagenta);


	OmegaPeak->SetLineColor(kGreen);

	CLAS6->Fit(OmegaPeak,"R");




	wPeak = OmegaPeak->GetParameter(1);
	wPeakErr = OmegaPeak->GetParError(1);

	wWidth = OmegaPeak->GetParameter(2);
	wWidthErr = OmegaPeak->GetParError(2);


	wYield = OmegaPeak->GetParameter(0)/0.8 * 40;
	wYieldErr = OmegaPeak->GetParError(0)/0.8 * 40;


	BkgdP0 = OmegaPeak->GetParameter(3);
	BkgdP1 = OmegaPeak->GetParameter(4);
	BkgdP2 = OmegaPeak->GetParameter(5);



	TF1 * OmegaBkgd2 = new TF1("OmegaBkgd","[0] + [1] * x + [2] * x * x",0.70,0.88);
	OmegaBkgd2->SetNpx(180);
	OmegaBkgd2->SetParameter(0,BkgdP0);
	OmegaBkgd2->SetParameter(1,BkgdP1);
	OmegaBkgd2->SetParameter(2,BkgdP2);
	OmegaBkgd2->SetLineWidth(2);
	OmegaBkgd2->SetLineStyle(3);
	OmegaBkgd2->SetLineColor(kOrange);



	float CLAS6Stat = wYield;

	TLegend * leg2 = new TLegend(0.14,0.50,0.45,0.75,NULL,"brNDC");
	leg2->SetBorderSize(0);
	leg2->SetTextSize(0.034);
	leg2->SetTextFont(42);
	leg2->SetFillStyle(0);
	leg2->SetLineWidth(1);


	leg2->AddEntry(CLAS12,Form("CLAS12: %.0f",CLAS12Stat),"LP");
	leg2->AddEntry(CLAS6,Form("CLAS6: %.0f",CLAS6Stat),"LP");
		
	CLAS12->SetMaximum(30000);

	CLAS12->Draw("ep");
	OmegaBkgd->Draw("SAME");

	CLAS6->Draw("p");
	OmegaBkgd2->Draw("SAME");
	
	leg2->Draw("SAME");

	lat->DrawLatex(0.15,0.85,"#omega(782) -> #pi^{+}#pi^{-}#pi^{0}");

	c->SaveAs("Plots/Mass/CLASComp.png");

}
