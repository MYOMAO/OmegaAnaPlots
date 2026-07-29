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

void OmegaMissing(TString infile, TString outfile){



	gStyle->SetOptStat(0);
	TCanvas * c = new TCanvas("c","c",600,600);
	c->SetLeftMargin(0.12);
	c->cd();	


	//TString infile = "RGANtuple.root";

	TFile * fin = new TFile(infile.Data());
	fin->cd();


	TTree * ntuple = (TTree * ) fin->Get("ntuple");


	int evt;

	int evtPre;

	int helicity;

	int pid;
	float px;
	float py;
	float pz;
	float vx;
	float vy;
	float vz;
	float vt;

	float p;
	float mass;
	int charge;
	int status;
	float chi2pid;


	ntuple->SetBranchAddress("evt",&evt);
	ntuple->SetBranchAddress("helicity",&helicity);
	
	ntuple->SetBranchAddress("pid",&pid);
	ntuple->SetBranchAddress("px",&px);
	ntuple->SetBranchAddress("py",&py);
	ntuple->SetBranchAddress("pz",&pz);

	ntuple->SetBranchAddress("vx",&vx);
	ntuple->SetBranchAddress("vy",&vy);
	ntuple->SetBranchAddress("vz",&vz);
	ntuple->SetBranchAddress("vt",&vt);
	ntuple->SetBranchAddress("charge",&charge);
	ntuple->SetBranchAddress("status",&status);
	ntuple->SetBranchAddress("chi2pid",&chi2pid);

	float Energy;

	int NGamma;


	int EvtID = 0;


	float SumE;


	evtPre = 0;
	evt = 0;


	TH1D * SumEHis = new TH1D("SumEHis","",100,0,20);
	SumEHis->GetXaxis()->SetTitle("Sum Paricle Energy in Event (GeV)");
	SumEHis->GetYaxis()->SetTitle("Number of Events");
	SumEHis->GetXaxis()->CenterTitle();
	SumEHis->GetYaxis()->CenterTitle();
	SumEHis->GetYaxis()->SetTitleOffset(1.7);

	SumEHis->SetMarkerStyle(21);
	SumEHis->SetMarkerColor(1);
	SumEHis->SetMarkerSize(1);
	SumEHis->SetLineColor(1);


	TH1D * PiPHis = new TH1D("PiPHis","",10,-0.5,9.5);
	PiPHis->GetXaxis()->SetTitle("Number of #pi^{+} Per Event");
	PiPHis->GetYaxis()->SetTitle("Number of Events");
	PiPHis->GetXaxis()->CenterTitle();
	PiPHis->GetYaxis()->CenterTitle();
	PiPHis->GetYaxis()->SetTitleOffset(1.7);
	PiPHis->SetMarkerStyle(21);
	PiPHis->SetMarkerColor(1);
	PiPHis->SetMarkerSize(1);
	PiPHis->SetLineColor(1);

	TH1D * PiMHis = new TH1D("PiMHis","",10,-0.5,9.5);
	PiMHis->GetXaxis()->SetTitle("Number of #pi^{-} Per Event");
	PiMHis->GetYaxis()->SetTitle("Number of Events");
	PiMHis->GetXaxis()->CenterTitle();
	PiMHis->GetYaxis()->CenterTitle();
	PiMHis->GetYaxis()->SetTitleOffset(1.7);
	PiMHis->SetMarkerStyle(21);
	PiMHis->SetMarkerColor(1);
	PiMHis->SetMarkerSize(1);
	PiMHis->SetLineColor(1);


	TH1D * PHis = new TH1D("PHis","",10,-0.5,9.5);
	PHis->GetXaxis()->SetTitle("Number of Protons Per Event");
	PHis->GetYaxis()->SetTitle("Number of Events");
	PHis->GetXaxis()->CenterTitle();
	PHis->GetYaxis()->CenterTitle();
	PHis->GetYaxis()->SetTitleOffset(1.7);
	PHis->SetMarkerStyle(21);
	PHis->SetMarkerColor(1);
	PHis->SetMarkerSize(1);
	PHis->SetLineColor(1);


	TH1D * KPHis = new TH1D("KPHis","",10,-0.5,9.5);
	KPHis->GetXaxis()->SetTitle("Number of K^{+} Per Event");
	KPHis->GetYaxis()->SetTitle("Number of Events");
	KPHis->GetXaxis()->CenterTitle();
	KPHis->GetYaxis()->CenterTitle();
	KPHis->GetYaxis()->SetTitleOffset(1.7);
	KPHis->SetMarkerStyle(21);
	KPHis->SetMarkerColor(1);
	KPHis->SetMarkerSize(1);
	KPHis->SetLineColor(1);

	TH1D * KMHis = new TH1D("KMHis","",10,-0.5,9.5);
	KMHis->GetXaxis()->SetTitle("Number of K^{-} Per Event");
	KMHis->GetYaxis()->SetTitle("Number of Events");
	KMHis->GetXaxis()->CenterTitle();
	KMHis->GetYaxis()->CenterTitle();
	KMHis->GetYaxis()->SetTitleOffset(1.7);
	KMHis->SetMarkerStyle(21);
	KMHis->SetMarkerColor(1);
	KMHis->SetMarkerSize(1);
	KMHis->SetLineColor(1);


	//	TFile * fout = new TFile("GlobalEvtFile.root","RECREATE");
	//	fout->cd();

	TFile * fout = new TFile(outfile.Data(),"RECREATE");
	fout->cd();


	int NPiP = 0;
	int NPiM = 0;
	int NP = 0;
	int NKP = 0;
	int NKM = 0;
	int NElec = 0;
	int NN = 0;

	float Gamma1Vx;
	float Gamma1Vy;
	float Gamma1Vz;
	float Gamma1Px;
	float Gamma1Py;
	float Gamma1Pz;
	float Gamma2Vx;
	float Gamma2Vy;
	float Gamma2Vz;
	float Gamma2Px;
	float Gamma2Py;
	float Gamma2Pz;



	int PairID = 0;

	float PairMass;

	float PairPx;
	float PairPy;
	float PairPz;
	float PairE;

	int SameVtx = 0;


	float PiPVx;
	float PiPVy;
	float PiPVz;
	float PiPPx;
	float PiPPy;
	float PiPPz;

	float PiMVx;
	float PiMVy;
	float PiMVz;
	float PiMPx;
	float PiMPy;
	float PiMPz;


	float TripletMass;

	float TripletPx;
	float TripletPy;
	float TripletPz;
	float TripletE;


	int NOther;
	int SumQ;
	float MissingMass;
	float MissingPx;
	float MissingPy;
	float MissingPz;
	float MissingE;

	float MissingMassPiZero;
	float MissingPxPiZero;
	float MissingPyPiZero;
	float MissingPzPiZero;
	float MissingEPiZero;

	float MissingMassOmega;
	float MissingPxOmega;
	float MissingPyOmega;
	float MissingPzOmega;
	float MissingEOmega;



	std::vector<float> QSquareVec;
	std::vector<float> tVec;
	std::vector<float> WVec;


	std::vector<int> PiPDetVec;
	std::vector<int> PiMDetVec;
	std::vector<int> PDetVec;
	std::vector<float> ProtonPxVec;
	std::vector<float> ProtonPyVec;
	std::vector<float> ProtonPzVec;

	std::vector<float> ElectronPxVec;
	std::vector<float> ElectronPyVec;
	std::vector<float> ElectronPzVec;

	std::vector<float> PiPChi2Pid;
	std::vector<float> PiMChi2Pid;
	std::vector<float> PChi2Pid;


	int PiPDet;
	int PiMDet;
	//	int PDet;
	std::vector<int> PDet;

	bool PiZeroEvt = false;
	bool OmegaEvt = false;
	int EvtHelicity;



	TTree * EvtAnaTree = new TTree("EvtAnaTree","EvtAnaTree");
	EvtAnaTree->Branch("EvtID",&EvtID);
	EvtAnaTree->Branch("EvtHelicity",&EvtHelicity);
	
	EvtAnaTree->Branch("PiZeroEvt",&PiZeroEvt);
	EvtAnaTree->Branch("OmegaEvt",&OmegaEvt);

	EvtAnaTree->Branch("NPiP",&NPiP);
	EvtAnaTree->Branch("NPiM",&NPiM);
	EvtAnaTree->Branch("NP",&NP);
	EvtAnaTree->Branch("NN",&NN);

	EvtAnaTree->Branch("NKP",&NKP);
	EvtAnaTree->Branch("NKM",&NKM);
	EvtAnaTree->Branch("NElec",&NElec);
	EvtAnaTree->Branch("NGamma",&NGamma);


	TTree * MissingTree = new TTree("MissingTree","MissingTree");
	MissingTree->Branch("EvtID",&EvtID);
	MissingTree->Branch("EvtHelicity",&EvtHelicity);
	MissingTree->Branch("PairID",&PairID);	
	MissingTree->Branch("QSquareVec",&QSquareVec);	
	MissingTree->Branch("tVec",&tVec);	
	MissingTree->Branch("WVec",&WVec);	

	MissingTree->Branch("NPiP",&NPiP);
	MissingTree->Branch("NPiM",&NPiM);
	MissingTree->Branch("NP",&NP);
	MissingTree->Branch("NN",&NN);

	MissingTree->Branch("NKP",&NKP);
	MissingTree->Branch("NKM",&NKM);
	MissingTree->Branch("NElec",&NElec);
	MissingTree->Branch("NGamma",&NGamma);

	MissingTree->Branch("NOther",&NOther);
	MissingTree->Branch("SumQ",&SumQ);

	MissingTree->Branch("SameVtx",&SameVtx);

	MissingTree->Branch("PairMass",&PairMass);
	MissingTree->Branch("PairPx",&PairPx);
	MissingTree->Branch("PairPy",&PairPy);
	MissingTree->Branch("PairPz",&PairPz);
	MissingTree->Branch("PairE",&PairE);


	MissingTree->Branch("Gamma1Px",&Gamma1Px);
	MissingTree->Branch("Gamma1Py",&Gamma1Py);
	MissingTree->Branch("Gamma1Pz",&Gamma1Pz);
	MissingTree->Branch("Gamma1Vx",&Gamma1Vx);
	MissingTree->Branch("Gamma1Vy",&Gamma1Vy);
	MissingTree->Branch("Gamma1Vz",&Gamma1Vz);

	MissingTree->Branch("Gamma2Px",&Gamma2Px);
	MissingTree->Branch("Gamma2Py",&Gamma2Py);
	MissingTree->Branch("Gamma2Pz",&Gamma2Pz);

	MissingTree->Branch("Gamma2Vx",&Gamma2Vx);
	MissingTree->Branch("Gamma2Vy",&Gamma2Vy);
	MissingTree->Branch("Gamma2Vz",&Gamma2Vz);

	MissingTree->Branch("PiPPx",&PiPPx);
	MissingTree->Branch("PiPPy",&PiPPy);
	MissingTree->Branch("PiPPz",&PiPPz);

	MissingTree->Branch("PiMPx",&PiMPx);
	MissingTree->Branch("PiMPy",&PiMPy);
	MissingTree->Branch("PiMPz",&PiMPz);

	MissingTree->Branch("PiPVx",&PiPVx);
	MissingTree->Branch("PiPVy",&PiPVy);
	MissingTree->Branch("PiPVz",&PiPVz);

	MissingTree->Branch("PiMVx",&PiMVx);
	MissingTree->Branch("PiMVy",&PiMVy);
	MissingTree->Branch("PiMVz",&PiMVz);

	MissingTree->Branch("PiPDet",&PiPDet);
	MissingTree->Branch("PiMDet",&PiMDet);
	MissingTree->Branch("PDetVec",&PDetVec);

	MissingTree->Branch("ProtonPxVec",&ProtonPxVec);
	MissingTree->Branch("ProtonPyVec",&ProtonPyVec);
	MissingTree->Branch("ProtonPzVec",&ProtonPzVec);
	MissingTree->Branch("ElectronPxVec",&ElectronPxVec);
	MissingTree->Branch("ElectronPyVec",&ElectronPyVec);
	MissingTree->Branch("ElectronPzVec",&ElectronPzVec);

	MissingTree->Branch("PiPChi2Pid",&PiPChi2Pid);
	MissingTree->Branch("PiMChi2Pid",&PiMChi2Pid);
	MissingTree->Branch("PChi2Pid",&PChi2Pid);


	MissingTree->Branch("TripletMass",&TripletMass);
	MissingTree->Branch("TripletPx",&TripletPx);
	MissingTree->Branch("TripletPy",&TripletPy);
	MissingTree->Branch("TripletPz",&TripletPz);
	MissingTree->Branch("TripletE",&TripletE);

	MissingTree->Branch("MissingMass",&MissingMass);
	MissingTree->Branch("MissingPx",&MissingPx);
	MissingTree->Branch("MissingPy",&MissingPy);
	MissingTree->Branch("MissingPz",&MissingPz);
	MissingTree->Branch("MissingE",&MissingE);


	MissingTree->Branch("MissingMassPiZero",&MissingMassPiZero);
	MissingTree->Branch("MissingPxPiZero",&MissingPxPiZero);
	MissingTree->Branch("MissingPyPiZero",&MissingPyPiZero);
	MissingTree->Branch("MissingPzPiZero",&MissingPzPiZero);
	MissingTree->Branch("MissingEPiZero",&MissingEPiZero);


	MissingTree->Branch("MissingMassOmega",&MissingMassOmega);
	MissingTree->Branch("MissingPxOmega",&MissingPxOmega);
	MissingTree->Branch("MissingPyOmega",&MissingPyOmega);
	MissingTree->Branch("MissingPzOmega",&MissingPzOmega);
	MissingTree->Branch("MissingEOmega",&MissingEOmega);


	TLorentzVector * EBeam = new TLorentzVector;
	TLorentzVector * Proton = new TLorentzVector;

	TLorentzVector * InitialSys = new TLorentzVector;

	TLorentzVector * FinalSys = new TLorentzVector;
	TLorentzVector * FinalSysPiZero = new TLorentzVector;
	TLorentzVector * FinalSysOmega = new TLorentzVector;

	TLorentzVector * Particle = new TLorentzVector;

	TLorentzVector * Missing = new TLorentzVector;

	TLorentzVector * MissingPiZero = new TLorentzVector;
	TLorentzVector * MissingOmega = new TLorentzVector;

	float ElecMass = 0.000511;
	float ElecBeamE = 10.6;

	float PMass = 0.938;
	float PEnergy = 0;

	EBeam->SetXYZM(0,0,ElecBeamE,ElecMass);

	Proton->SetXYZM(0,0,PEnergy,PMass);

	Missing->SetXYZM(0,0,0,0);

	*InitialSys = *EBeam + *Proton;

	FinalSys->SetPxPyPzE(0,0,0,0);
	FinalSysPiZero->SetPxPyPzE(0,0,0,0);
	FinalSysOmega->SetPxPyPzE(0,0,0,0);

	std::vector<TLorentzVector * > GammaAllVec;
	std::vector<TLorentzVector * > PiPAllVec;
	std::vector<TLorentzVector * > PiMAllVec;

	std::vector<TLorentzVector * > ElecAllVec;
	std::vector<TLorentzVector * > PAllVec;

	std::vector<float> GammaVxAllVec;
	std::vector<float> GammaVyAllVec;
	std::vector<float> GammaVzAllVec;

	int NEntries = ntuple->GetEntries();

	std::vector<float> PiPVxAllVec;
	std::vector<float> PiPVyAllVec;
	std::vector<float> PiPVzAllVec;

	std::vector<float> PiMVxAllVec;
	std::vector<float> PiMVyAllVec;
	std::vector<float> PiMVzAllVec;



	cout << "Total Entries ->Updated = " << NEntries << endl;

	PairID = 0;

	for(int i = 0; i < NEntries; i++){


		if(i%100000 == 0) cout << "i = " << i << endl;

		ntuple->GetEntry(i);
		EvtHelicity = helicity;

		if(evt != evtPre){


			SumEHis->Fill(SumE);
			EvtAnaTree->Fill();



			for(int k = 0; k < NElec; k++){


				TLorentzVector * ElecVec = (TLorentzVector *)  ElecAllVec.at(k);
				TLorentzVector * kVec = new TLorentzVector;
				* kVec = * ElecVec - *EBeam;

				float QSquare = kVec->M2();

				QSquareVec.push_back(QSquare);
			}

			for(int l = 0; l < NP; l++){

				TLorentzVector * PVec = (TLorentzVector *)  PAllVec.at(l);
				TLorentzVector * tCalVec = new TLorentzVector;
				* tCalVec = * Proton - *PVec;
				float tCal = tCalVec->M2();

				tVec.push_back(tCal);
			}


			for(int k = 0; k < NElec; k++){


				TLorentzVector * ElecVec = (TLorentzVector *)  ElecAllVec.at(k);
				TLorentzVector * kVec = new TLorentzVector;

				for(int l = 0; l < NP; l++){

					TLorentzVector * PVec = (TLorentzVector *)  PAllVec.at(l);
					* kVec = *EBeam + *Proton - *ElecVec; 
					float WVal = kVec->M();
					WVec.push_back(WVal);


				}


			}

			*Missing = *InitialSys - *FinalSys;

			MissingMass = Missing->M2();
			MissingPx = Missing->Px();
			MissingPy = Missing->Py();
			MissingPz = Missing->Pz();
			MissingE = Missing->E();







			if(NOther == 0 && NKP == 0 && NKM == 0 && NN  == 0 && NP == 1 && NElec == 1 && MissingMass > -0.3 && MissingMass < 1.5){





				if(NPiP > 0 && NPiM > 0){ //Missing Pi0


					TLorentzVector * PiZero = new TLorentzVector;

					* PiZero = *Missing;

					PairMass = PiZero->M();

					PairPx = PiZero->Px();
					PairPy = PiZero->Py();
					PairPz = PiZero->Pz();
					PairE = PiZero->E();

					if(PairMass > 0.11 && PairMass < 0.16){



						//Force the Mass
						float Px = PiZero->Px();
						float Py = PiZero->Py();
						float Pz = PiZero->Pz();
						float ForceMass = 0.13498;

						PiZero->SetXYZM(Px,Py,Pz,ForceMass);

						PiZeroEvt = true;

					}






					for(int r = 0; r < PiPAllVec.size(); r++){


						for(int u = 0; u < PiMAllVec.size(); u++){

							TLorentzVector * PiPVec = (TLorentzVector *)  PiPAllVec.at(r);
							TLorentzVector * PiMVec = (TLorentzVector *)  PiMAllVec.at(u);


							PiPVx = PiPVxAllVec.at(r);
							PiPVy = PiPVyAllVec.at(r);
							PiPVz = PiPVzAllVec.at(r);

							PiPPx = PiPVec->Px();
							PiPPy = PiPVec->Py();
							PiPPz = PiPVec->Pz();


							PiMVx = PiMVxAllVec.at(u);
							PiMVy = PiMVyAllVec.at(u);
							PiMVz = PiMVzAllVec.at(u);

							PiMPx = PiMVec->Px();
							PiMPy = PiMVec->Py();
							PiMPz = PiMVec->Pz();


							PiPDet = PiPDetVec.at(r);
							PiMDet = PiMDetVec.at(u);




							TLorentzVector * omega = new TLorentzVector;

							* omega = *PiPVec + *PiMVec + *PiZero;


							TripletMass = omega->M();
							TripletPx = omega->Px();
							TripletPy = omega->Py();
							TripletPz = omega->Pz();
							TripletE = omega->E();


							if(TripletMass > 0.72 && TripletMass < 0.88){



								//Force the Mass
								float Px = omega->Px();
								float Py = omega->Py();
								float Pz = omega->Pz();
								float ForceMass = 0.782;

								omega->SetXYZM(Px,Py,Pz,ForceMass);

								OmegaEvt = true;

							}


							for(int v = 0; v < NP; v++){

								ProtonPxVec.push_back(PAllVec.at(v)->Px());
								ProtonPyVec.push_back(PAllVec.at(v)->Py());
								ProtonPzVec.push_back(PAllVec.at(v)->Pz());


							}


							for(int w = 0; w < NElec; w++){


								ElectronPxVec.push_back(ElecAllVec.at(w)->Px());
								ElectronPyVec.push_back(ElecAllVec.at(w)->Py());
								ElectronPzVec.push_back(ElecAllVec.at(w)->Pz());

							}

							//if(OmegaEvt == true) * FinalSysOmega =  *FinalSys - *Gamma1Vec - *Gamma2Vec - *PiPVec - *PiMVec + *omega;





							//	MissingTree->Fill();
							if(TripletMass < 1.2 && TripletMass > 0){

								MissingTree->Fill();
								PairID++;
							}


						}

					}


				}

				if(NGamma > 1 && NPiP == 0 && NPiM > 0){


					for(int q = 0; q < GammaAllVec.size(); q++){

						for(int s = 0; s < GammaAllVec.size(); s++){



							if(s != q){


								TLorentzVector * Gamma1Vec = (TLorentzVector *)  GammaAllVec.at(q);
								TLorentzVector * Gamma2Vec = (TLorentzVector *)  GammaAllVec.at(s);

								TLorentzVector * PiZero = new TLorentzVector;
								* PiZero = *Gamma1Vec + *Gamma2Vec;

								PairMass = PiZero->M();

								PairPx = PiZero->Px();
								PairPy = PiZero->Py();
								PairPz = PiZero->Pz();
								PairE = PiZero->E();


								Gamma1Vx = GammaVxAllVec.at(q);
								Gamma2Vx = GammaVxAllVec.at(s);
								Gamma1Vy = GammaVyAllVec.at(q);
								Gamma2Vy = GammaVyAllVec.at(s);
								Gamma1Vz = GammaVzAllVec.at(q);
								Gamma2Vz = GammaVzAllVec.at(s);



								Gamma1Px = Gamma1Vec->Px();
								Gamma1Py = Gamma1Vec->Py();
								Gamma1Pz = Gamma1Vec->Pz();



								Gamma2Px = Gamma2Vec->Px();
								Gamma2Py = Gamma2Vec->Py();
								Gamma2Pz = Gamma2Vec->Pz();


								if(PairMass > 0.11 && PairMass < 0.16){



									//Force the Mass
									float Px = PiZero->Px();
									float Py = PiZero->Py();
									float Pz = PiZero->Pz();
									float ForceMass = 0.13498;

									PiZero->SetXYZM(Px,Py,Pz,ForceMass);

									PiZeroEvt = true;

								}


								//if(PiZeroEvt == true) * FinalSysPiZero =  *FinalSys - *Gamma1Vec - *Gamma2Vec + *PiZero;







								for(int u = 0; u < PiMAllVec.size(); u++){

									//TLorentzVector * PiPVec = (TLorentzVector *)  PiPAllVec.at(r);

									TLorentzVector  * PiPVec = new TLorentzVector;

									*PiPVec = *Missing;

									TLorentzVector * PiMVec = (TLorentzVector *)  PiMAllVec.at(u);


					
									PiPPx = PiPVec->Px();
									PiPPy = PiPVec->Py();
									PiPPz = PiPVec->Pz();


									PiMVx = PiMVxAllVec.at(u);
									PiMVy = PiMVyAllVec.at(u);
									PiMVz = PiMVzAllVec.at(u);

									PiMPx = PiMVec->Px();
									PiMPy = PiMVec->Py();
									PiMPz = PiMVec->Pz();




									TLorentzVector * omega = new TLorentzVector;

									* omega = *PiPVec + *PiMVec + *PiZero;


									TripletMass = omega->M();
									TripletPx = omega->Px();
									TripletPy = omega->Py();
									TripletPz = omega->Pz();
									TripletE = omega->E();


									if(TripletMass > 0.72 && TripletMass < 0.88){



										//Force the Mass
										float Px = omega->Px();
										float Py = omega->Py();
										float Pz = omega->Pz();
										float ForceMass = 0.782;

										omega->SetXYZM(Px,Py,Pz,ForceMass);

										OmegaEvt = true;

									}


									for(int v = 0; v < NP; v++){

										ProtonPxVec.push_back(PAllVec.at(v)->Px());
										ProtonPyVec.push_back(PAllVec.at(v)->Py());
										ProtonPzVec.push_back(PAllVec.at(v)->Pz());


									}


									for(int w = 0; w < NElec; w++){


										ElectronPxVec.push_back(ElecAllVec.at(w)->Px());
										ElectronPyVec.push_back(ElecAllVec.at(w)->Py());
										ElectronPzVec.push_back(ElecAllVec.at(w)->Pz());

									}

								//	if(OmegaEvt == true) * FinalSysOmega =  *FinalSys - *Gamma1Vec - *Gamma2Vec - *PiPVec - *PiMVec + *omega;



									if(TripletMass < 1.2 && TripletMass > 0){
										MissingTree->Fill();
										PairID++;
									}

								}






							}

						}



					}





				}





				if(NGamma > 1 && NPiP > 0 && NPiM == 0){


					for(int q = 0; q < GammaAllVec.size(); q++){

						for(int s = 0; s < GammaAllVec.size(); s++){



							if(s != q){


								TLorentzVector * Gamma1Vec = (TLorentzVector *)  GammaAllVec.at(q);
								TLorentzVector * Gamma2Vec = (TLorentzVector *)  GammaAllVec.at(s);

								TLorentzVector * PiZero = new TLorentzVector;
								* PiZero = *Gamma1Vec + *Gamma2Vec;

								PairMass = PiZero->M();

								PairPx = PiZero->Px();
								PairPy = PiZero->Py();
								PairPz = PiZero->Pz();
								PairE = PiZero->E();


								Gamma1Vx = GammaVxAllVec.at(q);
								Gamma2Vx = GammaVxAllVec.at(s);
								Gamma1Vy = GammaVyAllVec.at(q);
								Gamma2Vy = GammaVyAllVec.at(s);
								Gamma1Vz = GammaVzAllVec.at(q);
								Gamma2Vz = GammaVzAllVec.at(s);



								Gamma1Px = Gamma1Vec->Px();
								Gamma1Py = Gamma1Vec->Py();
								Gamma1Pz = Gamma1Vec->Pz();



								Gamma2Px = Gamma2Vec->Px();
								Gamma2Py = Gamma2Vec->Py();
								Gamma2Pz = Gamma2Vec->Pz();


								if(PairMass > 0.11 && PairMass < 0.16){



									//Force the Mass
									float Px = PiZero->Px();
									float Py = PiZero->Py();
									float Pz = PiZero->Pz();
									float ForceMass = 0.13498;

									PiZero->SetXYZM(Px,Py,Pz,ForceMass);

									PiZeroEvt = true;

								}


								//if(PiZeroEvt == true) * FinalSysPiZero =  *FinalSys - *Gamma1Vec - *Gamma2Vec + *PiZero;




								for(int r = 0; r < PiPAllVec.size(); r++){




									TLorentzVector * PiPVec = (TLorentzVector *)  PiPAllVec.at(r);
									//TLorentzVector * PiMVec = (TLorentzVector *)  PiMAllVec.at(u);
									TLorentzVector  * PiMVec = new TLorentzVector;

									*PiMVec = *Missing;

									PiPVx = PiPVxAllVec.at(r);
									PiPVy = PiPVyAllVec.at(r);
									PiPVz = PiPVzAllVec.at(r);

									PiPPx = PiPVec->Px();
									PiPPy = PiPVec->Py();
									PiPPz = PiPVec->Pz();


									PiMPx = PiMVec->Px();
									PiMPy = PiMVec->Py();
									PiMPz = PiMVec->Pz();






									TLorentzVector * omega = new TLorentzVector;

									* omega = *PiPVec + *PiMVec + *PiZero;


									TripletMass = omega->M();
									TripletPx = omega->Px();
									TripletPy = omega->Py();
									TripletPz = omega->Pz();
									TripletE = omega->E();


									if(TripletMass > 0.72 && TripletMass < 0.88){



										//Force the Mass
										float Px = omega->Px();
										float Py = omega->Py();
										float Pz = omega->Pz();
										float ForceMass = 0.782;

										omega->SetXYZM(Px,Py,Pz,ForceMass);

										OmegaEvt = true;

									}


									for(int v = 0; v < NP; v++){

										ProtonPxVec.push_back(PAllVec.at(v)->Px());
										ProtonPyVec.push_back(PAllVec.at(v)->Py());
										ProtonPzVec.push_back(PAllVec.at(v)->Pz());


									}


									for(int w = 0; w < NElec; w++){


										ElectronPxVec.push_back(ElecAllVec.at(w)->Px());
										ElectronPyVec.push_back(ElecAllVec.at(w)->Py());
										ElectronPzVec.push_back(ElecAllVec.at(w)->Pz());

									}

									if(OmegaEvt == true) * FinalSysOmega =  *FinalSys - *Gamma1Vec - *Gamma2Vec - *PiPVec - *PiMVec + *omega;




									if(TripletMass < 1.2 && TripletMass > 0){
										MissingTree->Fill();
										PairID++;
									}

	




								}




							}

						}



					}



				}

			}


			SumE = 0;


			NPiP = 0;
			NPiM = 0;
			NP = 0;
			NN = 0;

			NKP = 0;
			NKM = 0;
			NGamma = 0;
			NElec = 0;
			NOther = 0;
			SumQ = 0;


			GammaAllVec.clear();
			GammaVxAllVec.clear();
			GammaVyAllVec.clear();
			GammaVzAllVec.clear();

			PiPVxAllVec.clear();
			PiPVyAllVec.clear();
			PiPVzAllVec.clear();

			PiMVxAllVec.clear();
			PiMVyAllVec.clear();
			PiMVzAllVec.clear();

			PiPAllVec.clear();
			PiMAllVec.clear();
			FinalSys->SetXYZT(0,0,0,0);
			FinalSysPiZero->SetXYZT(0,0,0,0);
			FinalSysOmega->SetXYZT(0,0,0,0);

			ElecAllVec.clear();
			PAllVec.clear();
			QSquareVec.clear();
			tVec.clear();
			WVec.clear();

			PiPDetVec.clear();
			PiMDetVec.clear();
			PDetVec.clear();


			PiMChi2Pid.clear();
			PiPChi2Pid.clear();
			PChi2Pid.clear();

			ProtonPxVec.clear();
			ProtonPyVec.clear();
			ProtonPzVec.clear();

			ElectronPxVec.clear();
			ElectronPyVec.clear();
			ElectronPzVec.clear();
			
			EvtID++;
			PairID = 0;
			PiZeroEvt = false;
			OmegaEvt = false;

		}



		p = sqrt(px * px + py * py + pz * pz);

		mass = 0;

		if(pid == 22){
			mass = 0;
			NGamma++;

			TLorentzVector * GammaVec = new TLorentzVector;
			GammaVec->SetXYZM(px,py,pz,mass);

			GammaVxAllVec.push_back(vx);
			GammaVyAllVec.push_back(vy);
			GammaVzAllVec.push_back(vz);

			GammaAllVec.push_back(GammaVec);
		}else if(abs(pid) == 11){
			mass = 0.0005;
			if(pid == 11){
				NElec++;
				TLorentzVector * ElecVec = new TLorentzVector;
				ElecVec->SetXYZM(px,py,pz,mass);
				ElecAllVec.push_back(ElecVec);


			}
		}
		else if(abs(pid) == 211){
			mass = 0.13957039;
			if(pid == 211){
				NPiP++;

				TLorentzVector * PiPVec = new TLorentzVector;
				PiPVec->SetXYZM(px,py,pz,mass);

				PiPAllVec.push_back(PiPVec);
				PiPVxAllVec.push_back(vx);
				PiPVyAllVec.push_back(vy);
				PiPVzAllVec.push_back(vz);
				PiPDetVec.push_back(status);
				PiPChi2Pid.push_back(chi2pid);

			}else if(pid == -211){

				TLorentzVector * PiMVec = new TLorentzVector;
				PiMVec->SetXYZM(px,py,pz,mass);

				NPiM++;
				PiMAllVec.push_back(PiMVec);

				PiMVxAllVec.push_back(vx);
				PiMVyAllVec.push_back(vy);
				PiMVzAllVec.push_back(vz);
				PiMDetVec.push_back(status);
				PiMChi2Pid.push_back(chi2pid);

			}


		}else if(abs(pid) == 321){
			mass = 0.493677;

			if(pid == 321) NKP++;
			if(pid == -321) NKM++;


		}else if(abs(pid) == 2212){
			mass = 0.938;

			TLorentzVector * PVec = new TLorentzVector;
			PVec->SetXYZM(px,py,pz,mass);

			PAllVec.push_back(PVec);

			PChi2Pid.push_back(chi2pid);


			PDetVec.push_back(status);

			NP++;
		}
		else if(abs(pid) == 2112){

			mass = 0.939;

			NN++;
		}else{

			NOther++;
			mass = 0;
		}

		Energy = sqrt(p * p + mass * mass);

		Particle->SetPxPyPzE(px,py,pz,Energy);

		*FinalSys = *FinalSys + *Particle; 

		SumE = SumE + Energy;

		SumQ = SumQ + charge;

		evtPre = evt;
	}


	c->cd();



	SumEHis->Draw("ep");

	c->SaveAs("SumE.png");

	fout->cd();
	EvtAnaTree->Write();
	MissingTree->Write();
	fout->Close();


}



