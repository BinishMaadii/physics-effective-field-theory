#include <TROOT.h>
#include <TFile.h>
#include <TTree.h>
#include <TH1.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TLatex.h>
#include <TStyle.h>
#include <TAttAxis.h>
#include <TLorentzVector.h>
#include<TColor.h>
#include <vector>
#include <iostream>
#include <cstdlib>
#include<TChain.h>
#include "TChainIndex.h"
#include "TTreeIndex.h"
#include<TProfile.h>

#include <algorithm>
#include<TF1.h>
#include <TH2.h>
#include <assert.h>
#include <fstream>      // std::ofstream

#include <random>

#include "AtlasUtils.h"
#include "AtlasStyle.h"
#include "AtlasLabels.h"

using namespace std;

//Some functions
TH1D * define1dHistogram(TString hname, int nbins, double min, double max, TString xtitle, int color);
TH1D * definevar1dHistogram(TString hname, int xbinnum_5, double xbins_5[], TString xtitle, int color);
TH2D * define2dHistogram(TString hname, int nxbins, double xmin, double xmax, int nybins, double ymin, double ymax, TString xtitle,TString ytitle, int color);
TH2D * definevar2dHistogram(TString hname, int xbinnum_5, double xbins_5[], int ybinnum_5,double ybins_5[] , TString xtitle,TString ytitle, int color);
TProfile * defineVarProfile(TString hname, int xbinnum_5, double xbins_5[], int ybinnum_5,double ybins_5[] , TString xtitle,TString ytitle, int color = kBlue) ;


void addOverflow(TH1D *h);
void addUnderflow(TH1D *h);
void addOverflow2D(TH2D *h);
void addUnderflow2D(TH2D *h);
void DrawCanvas1D(TH1D *h, TString hname, std:: string process);
void DrawCanvasTProfile(TProfile *h, TString hname, std::string process);
void DrawCanvas2D(TH2D *h, TString hname, std::vector<const char*> bins_titles, std::string process);
void DrawCanvas2DdifferentBinning(TH2D *h, TString hname, std::string process);
void DrawCanvasTProfile(TProfile *h, TString hname, std::string process);
TH2D *normalizeReco(const TH2D *h);
std::vector<double> columnSum(const TH2D *h);
TH2D *recoNormalizedHisto(const TH2D *h, std::vector<double> vecColumnSum);
TH2D *normalizeTruth(const TH2D *h);
std::vector<double> rowSum(const TH2D *h);
TH2D *truthNormalizedHisto(const TH2D *h, std::vector<double> vecRowSum);
double getStressWeight(std::string variableName, Float_t VariableValue, double factor);
void SaveArrayOfHistograms1D(TH1D h[], std::string levelType , std::string process);
void SaveArrayOfHistograms2D(TH2D* h[], std::string levelType , std::string process);
void DrawCanvasTGraphAsymmErrors(TGraphAsymmErrors *gr, TString hname, std:: string process);
TH1D * addMChistos(TH1D * h_hfake, TH1D * h_efake, TH1D * h_prompt_y, TH1D * h_Wty, TH1D * h_other_tty, TH1D * h_tty);
double getStressWeightDataMC(std::string variableName, Float_t VariableValue, double factor, TH1D *h_data, TH1D *h_MC);


//float xbins_5[] = {20, 25, 30, 35, 40, 47, 55, 70, 85, 132, 180, 300} , ybins_5[] = {20, 25, 30, 35, 40, 47, 55, 70, 85, 132, 180, 300} ;
//const int xbinnum_5 = sizeof(xbins_5)/sizeof(Float_t) - 1, ybinnum_5 = sizeof(ybins_5)/sizeof(Float_t) - 1;




//Define Histos
TH2D *h_emuch_migmtx_ph_eta = define2dHistogram("", 10,   -3.,  3.,   10,   -3.,    3.,  "Reconstruction-level #eta^{#gamma} [GeV]", "Particle-level eta#^{#gamma} [GeV]", kBlue);
TH1D *h_emuch_ph_dR_rec_pl =define1dHistogram("", 20, 0.0, 2, "dR({#gamma}_rec, {#gamma}_pl)", kBlue);

TH1D *hvar_emuch_pl_ph_pt_tty_pdfweights_full_weighted[110]{nullptr};
TH1D *hvar_emuch_rec_ph_pt_tty_pdfweights_full_weighted[110]{nullptr};
TH2D *hvar_emuch_migmtx_ph_pt_tty_pdfweights_full_weighted[110]{nullptr};
TH1D *hvar_emuch_pl_ph_eta_tty_pdfweights_full_weighted[110]{nullptr};
TH1D *hvar_emuch_rec_ph_eta_tty_pdfweights_full_weighted[110]{nullptr};
TH2D *hvar_emuch_migmtx_ph_eta_tty_pdfweights_full_weighted[110]{nullptr};
TH1D *hvar_emuch_pl_min_dRly_tty_pdfweights_full_weighted[110]{nullptr};
TH1D *hvar_emuch_rec_min_dRly_tty_pdfweights_full_weighted[110]{nullptr};
TH2D *hvar_emuch_migmtx_min_dRly_tty_pdfweights_full_weighted[110]{nullptr};
TH1D *hvar_emuch_pl_dEtall_tty_pdfweights_full_weighted[110]{nullptr};
TH1D *hvar_emuch_rec_dEtall_tty_pdfweights_full_weighted[110]{nullptr};
TH2D *hvar_emuch_migmtx_dEtall_tty_pdfweights_full_weighted[110]{nullptr};
TH1D *hvar_emuch_pl_dPhill_tty_pdfweights_full_weighted[110]{nullptr};
TH1D *hvar_emuch_rec_dPhill_tty_pdfweights_full_weighted[110]{nullptr};
TH2D *hvar_emuch_migmtx_dPhill_tty_pdfweights_full_weighted[110]{nullptr};


TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_UP[9]{nullptr};
TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_DOWN[9]{nullptr};

TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_UP[4]{nullptr};
TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_DOWN[4]{nullptr};

TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_UP[4]{nullptr};
TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_DOWN[4]{nullptr};


TH1D *hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_UP[9]{nullptr};
TH1D *hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_DOWN[9]{nullptr};

TH1D *hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_UP[4]{nullptr};
TH1D *hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_DOWN[4]{nullptr};

TH1D *hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_UP[4]{nullptr};
TH1D *hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_DOWN[4]{nullptr};






//Weights Histograms

TH1D *h_v_rec_weight_pileup =define1dHistogram("", 30, 0.0, 3, "v_rec_weight_pileup", kBlue);
TH1D *h_v_rec_weight_leptonSF =define1dHistogram("", 30, 0.0, 3, "v_rec_weight_leptonSF", kBlue);
TH1D *h_v_rec_weight_photonSF =define1dHistogram("", 30, 0.0, 3, "v_rec_weight_photonSF", kBlue);
TH1D *h_v_rec_weight_mc =define1dHistogram("", 30, 0.0008, 0.0087, "v_rec_weight_mc", kBlue);
TH1D *h_v_weight_bTagSF_DL1r_77 =define1dHistogram("", 30, 0.7, 2.0, "v_weight_bTagSF_DL1r_77", kBlue);
TH1D *h_v_rec_weight_jvt =define1dHistogram("", 30, 0.0, 3, "v_rec_weight_jvt", kBlue);
TH1D *h_v_rec_weight_reco =define1dHistogram("",180 , -1, 1, "reco_weight", kBlue);
TH1D *h_v_part_weight_particle =define1dHistogram("",180 , -1, 1, "particle_weight", kBlue);
TH1D *h_v_rec_weight_norm_reco =define1dHistogram("",180 , 0, 2610999, "totalevents", kBlue);
TH1D *h_v_rec_weight_norm_particle =define1dHistogram("", 180, 0, 2610999, "fiducialevents", kBlue);
TH1D *h_v_part_weight_norm =define1dHistogram("", 180, -1, 1, "v_part_weight_norm", kBlue);
TH1D *h_v_rec_weight_lumi =define1dHistogram("", 30, 0.0,100, "v_rec_weight_lumi", kBlue);


//float xbins_5[] = {20,23,26,29,32,35,40,45,50,55,65,75,85,100,130,180,300} , ybins_5[] = {20,23,26,29,32,35,40,45,50,55,65,75,85,100,130,180,300} ;
//float xbins_5[] = {20,26,32,40,50,65,85,130,300} , ybins_5[] = {20,26,32,40,50,65,85,130,300} ;
//float xbins_5[] = {20, 24.5, 29, 34.5, 40, 47.5, 55, 70, 85, 132.5, 180, 300} , ybins_5[] = {20, 24.5, 29, 34.5, 40, 47.5, 55, 70, 85, 132.5, 180, 300} ;
//float xbins_5[] = {20, 24, 29, 35, 41, 47, 55, 70, 85, 135, 180, 300} , ybins_5[] = {20, 24, 29, 35, 41, 47, 55, 70, 85, 135, 180, 300} ;
//float xbins_5[] = {20, 25, 30, 35, 40, 47, 55, 70, 85, 135, 180, 300} , ybins_5[] = {20, 25, 30, 35, 40, 47, 55, 70, 85, 135, 180, 300} ;
double xbins_5[] = {20, 25, 30, 35, 40, 47, 55, 70, 85, 132, 180, 300, 500} , ybins_5[] = {20, 25, 30, 35, 40, 47, 55, 70, 85, 132, 180, 300,500} ;
const int xbinnum_5 = sizeof(xbins_5)/sizeof(Double_t) - 1, ybinnum_5 = sizeof(ybins_5)/sizeof(Double_t) - 1;


double xbins_5_pf[] = {20, 25, 29, 32, 35, 39, 42, 46, 51, 56, 62, 69, 78, 89, 102, 147, 191, 291, 500} , ybins_5_pf[] = {20, 25, 29, 32, 35, 39, 42, 46, 51, 56, 62, 69, 78, 89, 102, 147, 191, 291, 500} ;
const int xbinnum_5_pf = sizeof(xbins_5_pf)/sizeof(Double_t) - 1, ybinnum_5_pf = sizeof(ybins_5_pf)/sizeof(Double_t) - 1;




// JET and JES histograms 

/*
weight_norm =define1dHistogram("", 180, -3, 3, "v_rec_weight_norm", kBlue);

TH1D *hvar_emuch_pl_ph_pt_full_bin_test =definevar1dHistogram("", xbinnum_5_pf, xbins_5_pf, "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_pl_ph_pt_full =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
*/






      //full events
//-------------------------
//Resolution and Binning optimization




TH1D *h_emuch_rec_ph_pt_fineBins_weighted = new TH1D("h_emuch_rec_ph_pt_fineBins_weighted", "Reconstruction-level p_{T}(#gamma)", 280, 20, 500);
TProfile *hvar_emuch_pl_ph_pt_fineBins_res_tprofile  = new TProfile("hvar_emuch_pl_ph_pt_fineBins_res_tprofile", "ph_pt resolution", 56, 20, 500, -10, 10, "s");
TProfile *hvar_emuch_pl_ph_pt_fineBins_res_tprofile_weighted  = new TProfile("hvar_emuch_pl_ph_pt_fineBins_res_tprofile_weighted", "ph_pt resolution", 56, 20, 500, -1, 1, "s");
TH1D *h_emuch_rec_ph_pt_largeBins_weighted = new TH1D("h_emuch_rec_ph_pt_largeBins_weighted", "Reconstruction-level p_{T}(#gamma)", 280, 20, 500);
TProfile *hvar_emuch_pl_ph_pt_largeBins_res_tprofile  = new TProfile("hvar_emuch_pl_ph_pt_largeBins_res_tprofile", "ph_pt resolution", 56, 20, 500, -6, 6, "s");
TProfile *hvar_emuch_pl_ph_pt_largeBins_res_tprofile_weighted  = new TProfile("hvar_emuch_pl_ph_pt_largeBins_res_tprofile_weighted", "ph_pt resolution", 56, 20, 500, -1, 1, "s");
TProfile *hvar_emuch_pl_ph_pt_largeBins_errorOnmean_tprofile  = new TProfile("hvar_emuch_pl_ph_pt_largeBins_errorOnmean_tprofile", "ph_pt resolution", 56, 20, 500, -6, 6, "");

TProfile *hvar_emuch_pl_ph_pt_largeBins_errorOnmean_tprofile_1  = new TProfile("hvar_emuch_pl_ph_pt_largeBins_errorOnmean_tprofile_1", "ph_pt resolution", 56, 20, 500, -6, 6, "s");

TProfile *hvar_emuch_pl_ph_pt_largeBins_errorOnmean_tprofile_2  = new TProfile("hvar_emuch_pl_ph_pt_largeBins_errorOnmean_tprofile_2", "ph_pt resolution", 56, 20, 500, -6, 6, "2");




//---------------

//TH1D *h_emuch_rec_ph_pt_largeBins_weighted_N =definevar1dHistogram("", 56, xbins_5_pf, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue); 
//TProfile *hvar_emuch_pl_ph_pt_largeBins_res_tprofile_N = defineVarProfile("", 56,  xbins_5_pf, 56 , ybins_5_pf, "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue)

//----------Nominal Histograms---------------- // 

TH1D *hvar_emuch_rec_ph_pt_full =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_rec_ph_pt_full_weighted_N =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_rec_ph_pt_full_weighted_N_bin_test =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_rec_ph_pt_full_weighted_again =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_pl_ph_pt_full_bin_test =definevar1dHistogram("", xbinnum_5_pf, xbins_5_pf, "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_pl_ph_pt_full =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);



TH1D *hvar_emuch_pl_ph_pt_full_muRUp =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_pl_ph_pt_full_muRDn =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_pl_ph_pt_full_muFUp =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_pl_ph_pt_full_muFDn =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);


TH1D *hvar_emuch_pl_ph_pt_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_pl_ph_pt_full_weighted_1 =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_pl_ph_pt_full_weighted_2 =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_pl_ph_pt_full_weighted_3 =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_pl_ph_pt_full_weighted_again =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_pl_ph_pt_full_weighted_again_all =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_pl_ph_pt_full_weighted_false =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_allgenerated_pl_ph_pt_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH2D *hvar_emuch_migmtx_ph_pt_full = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH2D *hvar_emuch_migmtx_ph_pt_full_weighted = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);
//migration matrix of truth-matched photons
TH2D *hvar_emuch_migmtx_ph_pt_dRrecphPartph03_full = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

//=================================//


//dR bet reco and truth ph/El/Mu
TH1D *hvar_emuch_dRrecphPartph_full = new TH1D("hvar_emuch_dRrecphPartph_full", "dR(#gamma_{rec}, #gamma_{part})", 30, 0.0, 3);
TH1D *hvar_emuch_dRrecElPartEl_full = new TH1D("hvar_emuch_dRrecElPartEl_full", "dR(El_{rec}, El_{part})", 30, 0.0, 3);
TH1D *hvar_emuch_dRrecMuPartMu_full = new TH1D("hvar_emuch_dRrecMuPartMu_full", "dR(Mu_{rec}, Mu_{part})", 30, 0.0, 3);
     //train and test
TH1D *hvar_emuch_rec_ph_pt_train =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_pl_ph_pt_train =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH2D *hvar_emuch_migmtx_ph_pt_train = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_rec_ph_pt_test =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_pl_ph_pt_test =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH2D *hvar_emuch_migmtx_ph_pt_test = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);
     //final stress weight testing histos
     TH1D *hvar_emuch_pl_ph_pt_test_stress_nominal  =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
     TH1D *hvar_emuch_rec_ph_pt_test_stress_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
     TH1D *hvar_emuch_pl_ph_pt_test_stress_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
     TH1D *hvar_emuch_rec_ph_pt_train_stress =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
     TH1D *hvar_emuch_pl_ph_pt_train_stress  =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
     TH2D *hvar_emuch_migmtx_ph_pt_train_stress = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);
     TH1D *hvar_emuch_rec_ph_pt_test_stress_weighted_DataMC =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
     TH1D *hvar_emuch_pl_ph_pt_test_stress_weighted_DataMC =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);





// =========== photon pt ends here ========  //








/*
//float xbins_eta[] = {0.0,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.1,1.2,1.4,1.7,2.0,2.37} , ybins_eta[] = {0.0,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.1,1.2,1.4,1.7,2.0,2.37} ;
//float xbins_eta[] = {0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37} , ybins_eta[] = {0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37} ;
//float xbins_eta[] = {0.0, 0.15, 0.3, 0.45, 0.6, 0.75, 0.9, 1.05, 1.2, 1.6, 2.0, 2.37} , ybins_eta[] = {0.0, 0.15, 0.3, 0.45, 0.6, 0.75, 0.9, 1.05, 1.2, 1.6, 2.0, 2.37} ;
//float xbins_eta[] = {0.0, 0.15, 0.3, 0.45, 0.6, 0.75, 0.9, 1.05, 1.2, 1.6, 2.0, 2.37} , ybins_eta[] = {0.0, 0.15, 0.3, 0.45, 0.6, 0.75, 0.9, 1.05, 1.2, 1.6, 2.0, 2.37} ;
//float xbins_eta[] = {0.0, 0.15, 0.3, 0.45, 0.6, 0.75, 0.9, 1.05, 1.2, 1.55, 1.95, 2.37} , ybins_eta[] = {0.0, 0.15, 0.3, 0.45, 0.6, 0.75, 0.9, 1.05, 1.2, 1.55, 1.95, 2.37} ;
*/
//float xbins_eta_test[] = {0.0,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.1,1.2,1.4,1.7,2.0,2.37} ; 
//float xbins_eta[] = {0.0, 0.2, 0.4, 1.0, 1.2} , ybins_eta[] = {0.0, 0.2, 0.4, 1.0, 1.2} ;
double xbins_eta[] = {0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37} , ybins_eta[] = {0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37} ;
const int xbinnum_eta = sizeof(xbins_eta)/sizeof(Double_t) - 1, ybinnum_eta = sizeof(ybins_eta)/sizeof(Double_t) - 1;
//cout << "  xbinnum_eta = " <<  xbinnum_eta <<  endl; 


TH1D *hvar_emuch_pl_ph_eta_full =definevar1dHistogram("",xbinnum_eta , xbins_eta, "Particle-level |#eta(#gamma)|", kBlue); // truth
      //full events

TH1D *hvar_emuch_pl_ph_eta_full_1 =definevar1dHistogram("",xbinnum_eta , xbins_eta, "Particle-level |#eta(#gamma)|", kBlue); // truth

TH1D *hvar_emuch_rec_ph_eta_full =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);






TH1D *hvar_emuch_rec_ph_eta_full_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue); // nominal eta
//TH1D *hvar_emuch_pl_ph_eta_full =definevar1dHistogram("",xbinnum_eta , xbins_eta, "Particle-level |#eta(#gamma)|", kBlue); // truth 
TH1D *hvar_emuch_pl_ph_eta_full_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kRed);

TH2D *hvar_emuch_migmtx_ph_eta_full = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);
TH2D *hvar_emuch_migmtx_ph_eta_full_weighted = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);



//=========== Systematics ========

TH1D *hvar_emuch_rec_ph_eta_full_weighted_pileup_UP =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_rec_ph_eta_full_weighted_pileup_DOWN =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_rec_ph_eta_full_weighted_photonSF_effIso_UP =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_rec_ph_eta_full_weighted_photonSF_effIso_DOWN =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);

TH1D *hvar_emuch_rec_ph_eta_full_weighted_jvt_UP =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_rec_ph_eta_full_weighted_jvt_DOWN =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);


TH1D *hvar_emuch_rec_ph_eta_full_weighted_photonSF_ID_UP =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_rec_ph_eta_full_weighted_photonSF_ID_DOWN =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);

TH1D *hvar_emuch_rec_ph_eta_full_weighted_leptonSF_EL_SF_Reco_UP =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_rec_ph_eta_full_weighted_leptonSF_EL_SF_Reco_DOWN =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);

TH1D *hvar_emuch_rec_ph_eta_full_weighted_leptonSF_EL_SF_Trigger_UP =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstuction |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_rec_ph_eta_full_weighted_leptonSF_EL_SF_Trigger_DOWN =definevar1dHistogram("", xbinnum_eta, xbins_eta, "IDnstruction-level |#eta(#gamma)|", kBlue);


TH1D *hvar_emuch_rec_ph_eta_full_weighted_leptonSF_EL_SF_ID_UP =definevar1dHistogram("", xbinnum_eta, xbins_eta, "IDnstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_rec_ph_eta_full_weighted_leptonSF_EL_SF_ID_DOWN =definevar1dHistogram("", xbinnum_eta, xbins_eta, "IDnstruction-level |#eta(#gamma)|", kBlue);


TH1D *hvar_emuch_rec_ph_eta_full_weighted_leptonSF_EL_SF_Isol_UP =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Isolnstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_rec_ph_eta_full_weighted_leptonSF_EL_SF_Isol_DOWN =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Isolnstruction-level |#eta(#gamma)|", kBlue);


// ---------------

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_pileup_UP = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_pileup_DOWN = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_photonSF_effIso_UP = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_photonSF_effIso_DOWN = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);


TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_jvt_UP = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_jvt_DOWN = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);


TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_photonSF_ID_UP = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_photonSF_ID_DOWN = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_leptonSF_EL_SF_Reco_UP = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_leptonSF_EL_SF_Reco_DOWN = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);


TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_leptonSF_EL_SF_Trigger_UP = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "IDnstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_leptonSF_EL_SF_Trigger_DOWN = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "IDnstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);


TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_leptonSF_EL_SF_ID_UP = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "IDnstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_leptonSF_EL_SF_ID_DOWN = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "IDnstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);


TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_leptonSF_EL_SF_Isol_UP = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Isolnstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

TH2D *hvar_emuch_migmtx_ph_eta_full_weighted_leptonSF_EL_SF_Isol_DOWN = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Isolnstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);







TH1D *h_v_rec_weight_pt = definevar1dHistogram("", xbinnum_5, xbins_5, "weight reco pt", kBlue);
TH1D *h_v_part_weight_pt = definevar1dHistogram("", xbinnum_5, xbins_5, "weight particle pt", kBlue);
TH1D *h_v_rec_weight_eta =definevar1dHistogram("",xbinnum_eta , xbins_eta, "weight reco eta", kBlue); // truth
TH1D *h_v_part_weight_eta  =definevar1dHistogram("",xbinnum_eta , xbins_eta, "weight particle eta", kBlue); // truth






//h2_ph_etaNominal_ll_full_weighted_ttgamma_nominal
//TH2D *hvar_emuch_migmtx_ph_eta_full_weighted = definevar2dHistogram("", 8,   xbins_eta, 8,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue); 
//-------------------------
//Resolution and Binning optimization
TH1D *h_emuch_rec_ph_eta_fineBins_weighted = new TH1D("h_emuch_rec_ph_eta_fineBins_weighted", "Reconstruction-level |#eta(#gamma)|", 24, 0, 2.4);
TProfile *hvar_emuch_pl_ph_eta_fineBins_res_tprofile  = new TProfile("hvar_emuch_pl_ph_eta_fineBins_res_tprofile", "ph_eta resolution", 24, 0, 2.4, -0.06, 0.06, "s");
TProfile *hvar_emuch_pl_ph_eta_largeBins_res_tprofile  = new TProfile("hvar_emuch_pl_ph_eta_largeBins_res_tprofile", "ph_eta resolution", 24, 0, 2.4, -0.06, 0.06, "s");
TProfile *hvar_emuch_pl_ph_eta_largeBins_errorOnmean_tprofile  = new TProfile("hvar_emuch_pl_ph_eta_errorOnmean_res_tprofile", "ph_eta resolution", 24, 0, 2.4, -0.06, 0.06, "");
//--------------------------
     //train and test
TH1D *hvar_emuch_rec_ph_eta_train =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_pl_ph_eta_train =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kBlue);
TH2D *hvar_emuch_migmtx_ph_eta_train = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_rec_ph_eta_test =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_pl_ph_eta_test =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kBlue);
TH2D *hvar_emuch_migmtx_ph_eta_test = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);
     //Stress test
     //final stress weight testing histos
     TH1D *hvar_emuch_pl_ph_eta_test_stress_nominal  =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kBlue);
     TH1D *hvar_emuch_rec_ph_eta_test_stress_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
     TH1D *hvar_emuch_pl_ph_eta_test_stress_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kBlue);
     TH1D *hvar_emuch_rec_ph_eta_train_stress =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
     TH1D *hvar_emuch_pl_ph_eta_train_stress  =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kBlue);
     TH2D *hvar_emuch_migmtx_ph_eta_train_stress = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);
     TH1D *hvar_emuch_rec_ph_eta_test_stress_weighted_DataMC =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
     TH1D *hvar_emuch_pl_ph_eta_test_stress_weighted_DataMC =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kBlue);

//float xbins_min_dRly[] = {0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.2,1.4,1.6,1.8,2.0,2.3,2.7,5.0} , ybins_min_dRly[] = {0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.2,1.4,1.6,1.8,2.0,2.3,2.7,5.0} ;
//float xbins_min_dRly[] = {0.4,0.6,0.8,1.0,1.4,1.8,2.3,5.0} , ybins_min_dRly[] = {0.4,0.6,0.8,1.0,1.4,1.8,2.3,5.0} ;
//float xbins_min_dRly[] = {0.4, 0.55, 0.7, 0.85, 1.0, 1.3, 1.6, 1.95, 2.3, 2.7, 5.0} , ybins_min_dRly[] = {0.4, 0.55, 0.7, 0.85, 1.0, 1.3, 1.6, 1.95, 2.3, 2.7, 5.0} ;
//float xbins_min_dRly[] = {0.4, 0.55, 0.7, 0.85, 1.0, 1.3, 1.6, 2.0, 2.3, 2.7, 5.0} , ybins_min_dRly[] = {0.4, 0.55, 0.7, 0.85, 1.0, 1.3, 1.6, 2.0, 2.3, 2.7, 5.0} ;
//double xbins_min_dRly[] = {1.0, 1.3, 1.6, 2.0, 2.3, 2.7, 5.0} , ybins_min_dRly[] = {1.0, 1.3, 1.6, 2.0, 2.3, 2.7, 5.0} ;
double xbins_min_dRly[] = {1.0, 1.2, 1.4, 1.6, 1.8, 2.0, 2.2, 2.4, 2.6, 6.0} , ybins_min_dRly[] = {1.0, 1.2, 1.4, 1.6, 1.8, 2.0, 2.2, 2.4, 2.6, 6.0} ;
const int xbinnum_min_dRly = sizeof(xbins_min_dRly)/sizeof(Double_t) - 1, ybinnum_min_dRly = sizeof(ybins_min_dRly)/sizeof(Double_t) - 1;
      //full events
TH1D *hvar_emuch_rec_min_dRly_full =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
TH1D *hvar_emuch_rec_min_dRly_full_weighted =definevar1dHistogram("", xbinnum_min_dRly , xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
//TH1D *hvar_emuch_rec_min_dRly_full_weighted =define1dHistogram("",9,1,6 , "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);



TH1D *hvar_emuch_pl_min_dRly_full =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
TH1D *hvar_emuch_pl_min_dRly_full_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
//TH1D *hvar_emuch_pl_min_dRly_full_weighted =define1dHistogram("", 9,1,6, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);

TH2D *hvar_emuch_migmtx_min_dRly_full = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
TH2D *hvar_emuch_migmtx_min_dRly_full_weighted = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  xbinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
//TH2D *hvar_emuch_migmtx_min_dRly_full_weighted = define2dHistogram("", 9,1,6,9,1,6,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);





//Resolution and Binning optimization
TH1D *h_emuch_rec_min_dRly_fineBins_weighted = new TH1D("h_emuch_rec_min_dRly_fineBins_weighted", "Reconstruction-level #DeltaR(l,#gamma)", 30, 0.4, 3.4);
TProfile *hvar_emuch_pl_min_dRly_largeBins_res_tprofile  = new TProfile("hvar_emuch_pl_min_dRly_largeBins_res_tprofile", "#DeltaR(l,#gamma) resolution", 30, 0.4, 3.4, -0.03, 0.03, "s");
TProfile *hvar_emuch_pl_min_dRly_largeBins_errorOnmean_tprofile  = new TProfile("hvar_emuch_pl_min_dRly_largeBins_errorOnmean_tprofile", "#DeltaR(l,#gamma) resolution", 30, 0.4, 3.4, -0.03, 0.03, "");
TH1D *h_emuch_rec_min_dRly_recoMinustruth_0910 = new TH1D("h_emuch_rec_min_dRly_recoMinustruth_0910", "Reconstruction-level #DeltaR(l,#gamma)", 100, -1.0, 1.0);
TH1D *h_emuch_rec_min_dRly_recoMinustruth_0910_new = new TH1D("h_emuch_rec_min_dRly_recoMinustruth_0910_new", "Reconstruction-level #DeltaR(l,#gamma)", 100, -3.0, 3.0);
TH2D *hvar_emuch_pl_min_dRly_largeBins_res_2d = new TH2D("hvar_emuch_pl_min_dRly_largeBins_res_2d", "hvar_emuch_pl_min_dRly_largeBins_res_2d", 30, 0.4, 3.4, 500, -0.5, 0.5);
     //train and test
TH1D *hvar_emuch_rec_min_dRly_train =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
TH1D *hvar_emuch_pl_min_dRly_train =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
TH2D *hvar_emuch_migmtx_min_dRly_train = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
TH1D *hvar_emuch_rec_min_dRly_test =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
TH1D *hvar_emuch_pl_min_dRly_test =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
TH2D *hvar_emuch_migmtx_min_dRly_test = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);

     //final stress weight testing histos
     TH1D *hvar_emuch_pl_min_dRly_test_stress_nominal  =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
     TH1D *hvar_emuch_rec_min_dRly_test_stress_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
     TH1D *hvar_emuch_pl_min_dRly_test_stress_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
     TH1D *hvar_emuch_rec_min_dRly_train_stress =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
     TH1D *hvar_emuch_pl_min_dRly_train_stress  =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
     TH2D *hvar_emuch_migmtx_min_dRly_train_stress = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
     TH1D *hvar_emuch_rec_min_dRly_test_stress_weighted_DataMC =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
     TH1D *hvar_emuch_pl_min_dRly_test_stress_weighted_DataMC =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);

//float xbins_dEtall[] = { 0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.4,1.6,1.8,2.0,2.2,5.0} , ybins_dEtall[] = { 0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.4,1.6,1.8,2.0,2.2,5.0} ;
//float xbins_dEtall[] = { 0.0,0.4,0.8,1.2,1.6,2.0,5.0} , ybins_dEtall[] = { 0.0,0.4,0.8,1.2,1.6,2.0,5.0} ;
//float xbins_dEtall[] = {0.0, 0.3, 0.6, 0.9, 1.2, 1.5, 1.8, 3.4, 5.0} , ybins_dEtall[] = {0.0, 0.3, 0.6, 0.9, 1.2, 1.5, 1.8, 3.4, 5.0} ;
//float xbins_dEtall[] = {0.0, 0.3, 0.6, 0.9, 1.2, 1.5, 1.8, 2.2, 5.0} , ybins_dEtall[] = {0.0, 0.3, 0.6, 0.9, 1.2, 1.5, 1.8, 2.2, 5.0} ;
double xbins_dEtall[] = {0.0, 0.3, 0.6, 0.9, 1.2, 1.5, 1.8, 2.2, 5.0} , ybins_dEtall[] = {0.0, 0.3, 0.6, 0.9, 1.2, 1.5, 1.8, 2.2, 5.0} ;
const int xbinnum_dEtall = sizeof(xbins_dEtall)/sizeof(Double_t) - 1, ybinnum_dEtall = sizeof(ybins_dEtall)/sizeof(Double_t) - 1;
      //full events
TH1D *hvar_emuch_rec_dEtall_full =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
TH1D *hvar_emuch_rec_dEtall_full_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
TH1D *hvar_emuch_pl_dEtall_full =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
TH1D *hvar_emuch_pl_dEtall_full_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
TH2D *hvar_emuch_migmtx_dEtall_full = definevar2dHistogram("", xbinnum_dEtall,   xbins_dEtall,  ybinnum_dEtall,  ybins_dEtall,  "Reconstruction-level |#Delta#eta(l,l)|", "Particle-level |#Delta#eta(l,l)|", kBlue);
TH2D *hvar_emuch_migmtx_dEtall_full_weighted = definevar2dHistogram("", xbinnum_dEtall,   xbins_dEtall,  ybinnum_dEtall,  ybins_dEtall,  "Reconstruction-level |#Delta#eta(l,l)|", "Particle-level |#Delta#eta(l,l)|", kBlue);
//Resolution and Binning optimization
TH1D *h_emuch_rec_dEtall_fineBins_weighted = new TH1D("h_emuch_rec_dEtall_fineBins_weighted", "Reconstruction-level |#Delta#eta(l,l)|", 25, 0.0, 2.5);
TProfile *hvar_emuch_pl_dEtall_largeBins_res_tprofile  = new TProfile("hvar_emuch_pl_dEtall_largeBins_res_tprofile", "|#Delta#eta(l,l)| resolution", 25, 0.0, 2.5, -0.06, 0.06, "s");
TProfile *hvar_emuch_pl_dEtall_largeBins_errorOnmean_tprofile  = new TProfile("hvar_emuch_pl_dEtall_largeBins_errorOnmean_tprofile", "|#Delta#eta(l,l)| resolution", 25, 0.0, 2.5, -0.06, 0.06, "");
     //train and test
TH1D *hvar_emuch_rec_dEtall_train =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
TH1D *hvar_emuch_pl_dEtall_train =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
TH2D *hvar_emuch_migmtx_dEtall_train = definevar2dHistogram("", xbinnum_dEtall,   xbins_dEtall,  ybinnum_dEtall,  ybins_dEtall,  "Reconstruction-level |#Delta#eta(l,l)|", "Particle-level |#Delta#eta(l,l)|", kBlue);
TH1D *hvar_emuch_rec_dEtall_test =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
TH1D *hvar_emuch_pl_dEtall_test =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
TH2D *hvar_emuch_migmtx_dEtall_test = definevar2dHistogram("", xbinnum_dEtall,   xbins_dEtall,  ybinnum_dEtall,  ybins_dEtall,  "Reconstruction-level |#Delta#eta(l,l)|", "Particle-level |#Delta#eta(l,l)|", kBlue);

     //final stress weight testing histos
     TH1D *hvar_emuch_pl_dEtall_test_stress_nominal  =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
     TH1D *hvar_emuch_rec_dEtall_test_stress_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
     TH1D *hvar_emuch_pl_dEtall_test_stress_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
     TH1D *hvar_emuch_rec_dEtall_train_stress =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
     TH1D *hvar_emuch_pl_dEtall_train_stress  =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
     TH2D *hvar_emuch_migmtx_dEtall_train_stress = definevar2dHistogram("", xbinnum_dEtall,   xbins_dEtall,  ybinnum_dEtall,  ybins_dEtall,  "Reconstruction-level |#Delta#eta(l,l)|", "Particle-level |#Delta#eta(l,l)|", kBlue);
     TH1D *hvar_emuch_rec_dEtall_test_stress_weighted_DataMC =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
     TH1D *hvar_emuch_pl_dEtall_test_stress_weighted_DataMC =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);

//float xbins_dPhill[] = {0.0,0.5,0.9,1.2,1.5,1.7,1.9,2.1,2.3,2.5,2.6,2.7,2.8,2.9,3.0,3.14} , ybins_dPhill[] = {0.0,0.5,0.9,1.2,1.5,1.7,1.9,2.1,2.3,2.5,2.6,2.7,2.8,2.9,3.0,3.14} ;
//float xbins_dPhill[] = {0.0,0.9,1.5,1.9,2.3,2.6,2.8,3.0,3.14} , ybins_dPhill[] = {0.0,0.9,1.5,1.9,2.3,2.6,2.8,3.0,3.14} ;
//float xbins_dPhill[] = {0.0, 0.6, 1.2, 1.55, 1.9, 2.2, 2.5, 2.65, 2.8, 2.97, 3.14} , ybins_dPhill[] = {0.0, 0.6, 1.2, 1.55, 1.9, 2.2, 2.5, 2.65, 2.8, 2.97, 3.14} ;
//float xbins_dPhill[] = {0.0, 0.6, 1.2, 1.5, 1.9, 2.2, 2.5, 2.6, 2.8, 3.0, 3.14} , ybins_dPhill[] = {0.0, 0.6, 1.2, 1.5, 1.9, 2.2, 2.5, 2.6, 2.8, 3.0, 3.14} ;
double xbins_dPhill[] = {0.0, 0.6, 1.2, 1.6, 1.9, 2.2, 2.4, 2.6, 2.8, 3.0, 3.14} , ybins_dPhill[] = {0.0, 0.6, 1.2, 1.6, 1.9, 2.2, 2.4, 2.6, 2.8, 3.0, 3.14} ;
const int xbinnum_dPhill = sizeof(xbins_dPhill)/sizeof(Double_t) - 1, ybinnum_dPhill = sizeof(ybins_dPhill)/sizeof(Double_t) - 1;
      //full events
TH1D *hvar_emuch_rec_dPhill_full =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
TH1D *hvar_emuch_rec_dPhill_full_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
TH1D *hvar_emuch_pl_dPhill_full =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
TH1D *hvar_emuch_pl_dPhill_full_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dPhill_full = definevar2dHistogram("", xbinnum_dPhill,   xbins_dPhill,  ybinnum_dPhill,  ybins_dPhill,  "Reconstruction-level #Delta#phi(l,l)", "Particle-level #Delta#phi(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dPhill_full_weighted = definevar2dHistogram("", xbinnum_dPhill,   xbins_dPhill,  ybinnum_dPhill,  ybins_dPhill,  "Reconstruction-level #Delta#phi(l,l)", "Particle-level #Delta#phi(l,l)", kBlue);
//Resolution and Binning optimization
TH1D *h_emuch_rec_dPhill_fineBins_weighted = new TH1D("h_emuch_rec_dPhill_fineBins_weighted", "Reconstruction-level #Delta#phi(l,l)", 31, 0.0, 3.14);
TProfile *hvar_emuch_pl_dPhill_largeBins_res_tprofile  = new TProfile("hvar_emuch_pl_dPhill_largeBins_res_tprofile", "#Delta#phi(l,l) resolution", 31, 0.0, 3.14, -0.06, 0.06, "s");
TProfile *hvar_emuch_pl_dPhill_largeBins_errorOnmean_tprofile  = new TProfile("hvar_emuch_pl_dPhill_largeBins_errorOnmean_tprofile", "#Delta#phi(l,l) resolution", 31, 0.0, 3.14, -0.06, 0.06, "");
     //train and test
TH1D *hvar_emuch_rec_dPhill_train =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
TH1D *hvar_emuch_pl_dPhill_train =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dPhill_train = definevar2dHistogram("", xbinnum_dPhill,   xbins_dPhill,  ybinnum_dPhill,  ybins_dPhill,  "Reconstruction-level #Delta#phi(l,l)", "Particle-level #Delta#phi(l,l)", kBlue);
TH1D *hvar_emuch_rec_dPhill_test =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
TH1D *hvar_emuch_pl_dPhill_test =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dPhill_test = definevar2dHistogram("", xbinnum_dPhill,   xbins_dPhill,  ybinnum_dPhill,  ybins_dPhill,  "Reconstruction-level #Delta#phi(l,l)", "Particle-level #Delta#phi(l,l)", kBlue);

     //final stress weight testing histos
     TH1D *hvar_emuch_pl_dPhill_test_stress_nominal  =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
     TH1D *hvar_emuch_rec_dPhill_test_stress_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
     TH1D *hvar_emuch_pl_dPhill_test_stress_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
     TH1D *hvar_emuch_rec_dPhill_train_stress =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
     TH1D *hvar_emuch_pl_dPhill_train_stress  =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
     TH2D *hvar_emuch_migmtx_dPhill_train_stress = definevar2dHistogram("", xbinnum_dPhill,   xbins_dPhill,  ybinnum_dPhill,  ybins_dPhill,  "Reconstruction-level #Delta#phi(l,l)", "Particle-level #Delta#phi(l,l)", kBlue);
     TH1D *hvar_emuch_rec_dPhill_test_stress_weighted_DataMC =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
     TH1D *hvar_emuch_pl_dPhill_test_stress_weighted_DataMC =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
//dR(l,l) variant binning
      //full events
TH1D *hvar_emuch_rec_dRll_full =define1dHistogram("", 15, 0, 6.28, "Reconstruction-level #DeltaR(l,l)", kBlue);
TH1D *hvar_emuch_pl_dRll_full =define1dHistogram("", 15, 0, 6.28, "Particle-level min #DeltaR(l,l)", kBlue);
TH1D *hvar_emuch_pl_dRll_full_weighted =define1dHistogram("", 15, 0, 6.28, "Particle-level #DeltaR(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dRll_full = define2dHistogram("", 15, 0,   6.28, 15, 0,  6.28,  "Reconstruction-level #DeltaR(l,l)", "Particle-level #DeltaR(l,l)", kBlue);
     //train and test
TH1D *hvar_emuch_rec_dRll_train =define1dHistogram("", 15, 0, 6.28, "Reconstruction-level #DeltaR(l,l)", kBlue);
TH1D *hvar_emuch_pl_dRll_train =define1dHistogram("", 15, 0, 6.28, "Particle-level #DeltaR(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dRll_train = define2dHistogram("", 15, 0,   6.28, 15, 0,  6.28,  "Reconstruction-level #DeltaR(l,l)", "Particle-level #DeltaR(l,l)", kBlue);
TH1D *hvar_emuch_rec_dRll_test =define1dHistogram("", 15, 0, 6.28, "Reconstruction-level #DeltaR(l,l)", kBlue);
TH1D *hvar_emuch_pl_dRll_test =define1dHistogram("", 15, 0, 6.28, "Particle-level #DeltaR(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dRll_test = define2dHistogram("", 15, 0,   6.28, 15, 0,  6.28,  "Reconstruction-level #DeltaR(l,l)", "Particle-level #DeltaR(l,l)", kBlue);

//dR(y,subB) variant binning
double xbins_dRysubB[] = {0.0,1.0,2.0,3.0,4.0,5.0} , ybins_dRysubB[] = {0.0,1.0,2.0,3.0,4.0,5.0} ;
const int xbinnum_dRysubB = sizeof(xbins_dRysubB)/sizeof(Double_t) - 1, ybinnum_dRysubB = sizeof(ybins_dRysubB)/sizeof(Double_t) - 1;
      //full events
TH1D *hvar_emuch_rec_dRysubB_full =definevar1dHistogram("", xbinnum_dRysubB, xbins_dRysubB, "Reconstruction-level #DeltaR(sub-b,#gamma)", kBlue);
TH1D *hvar_emuch_pl_dRysubB_full =definevar1dHistogram("", xbinnum_dRysubB, xbins_dRysubB, "Particle-level #DeltaR(sub-b,#gamma)", kBlue);
TH1D *hvar_emuch_pl_dRysubB_full_weighted =definevar1dHistogram("", xbinnum_dRysubB, xbins_dRysubB, "Particle-level #DeltaR(sub-b,#gamma)", kBlue);
TH2D *hvar_emuch_migmtx_dRysubB_full = definevar2dHistogram("", xbinnum_dRysubB,   xbins_dRysubB,  ybinnum_dRysubB,  ybins_dRysubB,  "Reconstruction-level #DeltaR(sub-b,#gamma)", "Particle-level #DeltaR(sub-b,#gamma)", kBlue);
     //train and test
TH1D *hvar_emuch_rec_dRysubB_train =definevar1dHistogram("", xbinnum_dRysubB, xbins_dRysubB, "Reconstruction-level #DeltaR(sub-b,#gamma)", kBlue);
TH1D *hvar_emuch_pl_dRysubB_train =definevar1dHistogram("", xbinnum_dRysubB, xbins_dRysubB, "Particle-level #DeltaR(sub-b,#gamma)", kBlue);
TH2D *hvar_emuch_migmtx_dRysubB_train = definevar2dHistogram("", xbinnum_dRysubB,   xbins_dRysubB,  ybinnum_dRysubB,  ybins_dRysubB,  "Reconstruction-level #DeltaR(sub-b,#gamma)", "Particle-level #DeltaR(sub-b,#gamma)", kBlue);
TH1D *hvar_emuch_rec_dRysubB_test =definevar1dHistogram("", xbinnum_dRysubB, xbins_dRysubB, "Reconstruction-level #DeltaR(sub-b,#gamma)", kBlue);
TH1D *hvar_emuch_pl_dRysubB_test =definevar1dHistogram("", xbinnum_dRysubB, xbins_dRysubB, "Particle-level #DeltaR(sub-b,#gamma)", kBlue);
TH2D *hvar_emuch_migmtx_dRysubB_test = definevar2dHistogram("", xbinnum_dRysubB,   xbins_dRysubB,  ybinnum_dRysubB,  ybins_dRysubB,  "Reconstruction-level #DeltaR(sub-b,#gamma)", "Particle-level #DeltaR(sub-b,#gamma)", kBlue);


//---------------------
// Particle level histos
TH1D *h_part_mindRly = define1dHistogram("", 20, 0.0, 2, "Particle-level dR(y, l)_{min}", kBlue);
TH1D *h_part_dRly    = define1dHistogram("", 20, 0.0, 2, "Particle-level dR(y, l)", kBlue);
TH1D *h_part_dRby    = define1dHistogram("", 20, 0.0, 2, "Particle-level dR(y, b)", kBlue);
TH1D *h_part_dRll    = define1dHistogram("", 20, 0.0, 2, "Particle-level dR(l, l)", kBlue);
TH1D *h_part_dRbb    = define1dHistogram("", 20, 0.0, 2, "Particle-level dR(b, b)", kBlue);
TH1D *h_part_dRlb    = define1dHistogram("", 20, 0.0, 2, "Particle-level dR(l, b)", kBlue);


TH1D *h_part_b_from_tbar_pt     = define1dHistogram("", 20, 0.0, 400, "Particle-level bbar_pt", kBlue);
TH1D *h_part_b_from_tbar_eta    = define1dHistogram("", 10, 0.0, 2.5, "Particle-level bbar_eta", kBlue);
TH1D *h_part_b_from_t_pt     = define1dHistogram("", 20, 0.0, 400, "Particle-level b_pt", kBlue);
TH1D *h_part_b_from_t_eta    = define1dHistogram("", 10, 0.0, 2.5, "Particle-level b_eta", kBlue);
TH1D *h_part_leading_b_pt     = define1dHistogram("", 20, 0.0, 400, "Particle-level leading-b_pt", kBlue);
TH1D *h_part_subleading_b_pt     = define1dHistogram("", 20, 0.0, 200, "Particle-level subleading-b_pt", kBlue);


//####
//systematics

//---------------
//   tty_muR
//--------------
//ph_pt
//tty_muR_up
TH1D *hvar_emuch_rec_ph_pt_tty_muRUp_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_pl_ph_pt_tty_muRUp_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH2D *hvar_emuch_migmtx_ph_pt_tty_muRUp_full_weighted = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

//ph_pt
//tty_muR_dn
TH1D *hvar_emuch_rec_ph_pt_tty_muRDn_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_pl_ph_pt_tty_muRDn_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH2D *hvar_emuch_migmtx_ph_pt_tty_muRDn_full_weighted = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);
//####

//ph_eta
//tty_muR_up
TH1D *hvar_emuch_rec_ph_eta_tty_muRUp_full_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_pl_ph_eta_tty_muRUp_full_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kBlue);
TH2D *hvar_emuch_migmtx_ph_eta_tty_muRUp_full_weighted = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

//ph_eta
//tty_muR_dn
TH1D *hvar_emuch_rec_ph_eta_tty_muRDn_full_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_pl_ph_eta_tty_muRDn_full_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kBlue);
TH2D *hvar_emuch_migmtx_ph_eta_tty_muRDn_full_weighted = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);
//####

//min_dRly
//tty_muR_up
TH1D *hvar_emuch_rec_min_dRly_tty_muRUp_full_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
TH1D *hvar_emuch_pl_min_dRly_tty_muRUp_full_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
TH2D *hvar_emuch_migmtx_min_dRly_tty_muRUp_full_weighted = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);

//min_dRly
//tty_muR_dn
TH1D *hvar_emuch_rec_min_dRly_tty_muRDn_full_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
TH1D *hvar_emuch_pl_min_dRly_tty_muRDn_full_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
TH2D *hvar_emuch_migmtx_min_dRly_tty_muRDn_full_weighted = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
//####


//dEtall
//tty_muR_up
TH1D *hvar_emuch_rec_dEtall_tty_muRUp_full_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
TH1D *hvar_emuch_pl_dEtall_tty_muRUp_full_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
TH2D *hvar_emuch_migmtx_dEtall_tty_muRUp_full_weighted = definevar2dHistogram("", xbinnum_dEtall,   xbins_dEtall,  ybinnum_dEtall,  ybins_dEtall,  "Reconstruction-level |#Delta#eta(l,l)|", "Particle-level |#Delta#eta(l,l)|", kBlue);

//dEtall
//tty_muR_dn
TH1D *hvar_emuch_rec_dEtall_tty_muRDn_full_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
TH1D *hvar_emuch_pl_dEtall_tty_muRDn_full_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
TH2D *hvar_emuch_migmtx_dEtall_tty_muRDn_full_weighted = definevar2dHistogram("", xbinnum_dEtall,   xbins_dEtall,  ybinnum_dEtall,  ybins_dEtall,  "Reconstruction-level |#Delta#eta(l,l)|", "Particle-level |#Delta#eta(l,l)|", kBlue);
//####

//dPhill
//tty_muR_up
TH1D *hvar_emuch_rec_dPhill_tty_muRUp_full_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
TH1D *hvar_emuch_pl_dPhill_tty_muRUp_full_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dPhill_tty_muRUp_full_weighted = definevar2dHistogram("", xbinnum_dPhill,   xbins_dPhill,  ybinnum_dPhill,  ybins_dPhill,  "Reconstruction-level #Delta#phi(l,l)", "Particle-level #Delta#phi(l,l)", kBlue);

//dPhill
//tty_muR_dn
TH1D *hvar_emuch_rec_dPhill_tty_muRDn_full_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
TH1D *hvar_emuch_pl_dPhill_tty_muRDn_full_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dPhill_tty_muRDn_full_weighted = definevar2dHistogram("", xbinnum_dPhill,   xbins_dPhill,  ybinnum_dPhill,  ybins_dPhill,  "Reconstruction-level #Delta#phi(l,l)", "Particle-level #Delta#phi(l,l)", kBlue);
//####
//------------------------------


//---------------
//   tty_muF
//--------------
//ph_pt
//tty_muF_up
TH1D *hvar_emuch_rec_ph_pt_tty_muFUp_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_pl_ph_pt_tty_muFUp_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH2D *hvar_emuch_migmtx_ph_pt_tty_muFUp_full_weighted = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

//ph_pt
//tty_muF_dn
TH1D *hvar_emuch_rec_ph_pt_tty_muFDn_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);
TH1D *hvar_emuch_pl_ph_pt_tty_muFDn_full_weighted =definevar1dHistogram("", xbinnum_5, xbins_5, "Particle-level p_{T}(#gamma) [GeV]", kBlue);
TH2D *hvar_emuch_migmtx_ph_pt_tty_muFDn_full_weighted = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);
//####

//ph_eta
//tty_muF_up
TH1D *hvar_emuch_rec_ph_eta_tty_muFUp_full_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_pl_ph_eta_tty_muFUp_full_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kBlue);
TH2D *hvar_emuch_migmtx_ph_eta_tty_muFUp_full_weighted = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);

//ph_eta
//tty_muF_dn
TH1D *hvar_emuch_rec_ph_eta_tty_muFDn_full_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Reconstruction-level |#eta(#gamma)|", kBlue);
TH1D *hvar_emuch_pl_ph_eta_tty_muFDn_full_weighted =definevar1dHistogram("", xbinnum_eta, xbins_eta, "Particle-level |#eta(#gamma)|", kBlue);
TH2D *hvar_emuch_migmtx_ph_eta_tty_muFDn_full_weighted = definevar2dHistogram("", xbinnum_eta,   xbins_eta,  ybinnum_eta,  ybins_eta,  "Reconstruction-level |#eta(#gamma)|", "Particle-level |#eta(#gamma)|", kBlue);
//####

//min_dRly
//tty_muF_up
TH1D *hvar_emuch_rec_min_dRly_tty_muFUp_full_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
TH1D *hvar_emuch_pl_min_dRly_tty_muFUp_full_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
TH2D *hvar_emuch_migmtx_min_dRly_tty_muFUp_full_weighted = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);

//min_dRly
//tty_muF_dn
TH1D *hvar_emuch_rec_min_dRly_tty_muFDn_full_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min}", kBlue);
TH1D *hvar_emuch_pl_min_dRly_tty_muFDn_full_weighted =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
TH2D *hvar_emuch_migmtx_min_dRly_tty_muFDn_full_weighted = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);
//####


//dEtall
//tty_muF_up
TH1D *hvar_emuch_rec_dEtall_tty_muFUp_full_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
TH1D *hvar_emuch_pl_dEtall_tty_muFUp_full_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
TH2D *hvar_emuch_migmtx_dEtall_tty_muFUp_full_weighted = definevar2dHistogram("", xbinnum_dEtall,   xbins_dEtall,  ybinnum_dEtall,  ybins_dEtall,  "Reconstruction-level |#Delta#eta(l,l)|", "Particle-level |#Delta#eta(l,l)|", kBlue);

//dEtall
//tty_muF_dn
TH1D *hvar_emuch_rec_dEtall_tty_muFDn_full_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Reconstruction-level |#Delta#eta(l,l)|", kBlue);
TH1D *hvar_emuch_pl_dEtall_tty_muFDn_full_weighted =definevar1dHistogram("", xbinnum_dEtall, xbins_dEtall, "Particle-level |#Delta#eta(l,l)|", kBlue);
TH2D *hvar_emuch_migmtx_dEtall_tty_muFDn_full_weighted = definevar2dHistogram("", xbinnum_dEtall,   xbins_dEtall,  ybinnum_dEtall,  ybins_dEtall,  "Reconstruction-level |#Delta#eta(l,l)|", "Particle-level |#Delta#eta(l,l)|", kBlue);
//####

//dPhill
//tty_muF_up
TH1D *hvar_emuch_rec_dPhill_tty_muFUp_full_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
TH1D *hvar_emuch_pl_dPhill_tty_muFUp_full_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dPhill_tty_muFUp_full_weighted = definevar2dHistogram("", xbinnum_dPhill,   xbins_dPhill,  ybinnum_dPhill,  ybins_dPhill,  "Reconstruction-level #Delta#phi(l,l)", "Particle-level #Delta#phi(l,l)", kBlue);

//dPhill
//tty_muF_dn
TH1D *hvar_emuch_rec_dPhill_tty_muFDn_full_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Reconstruction-level #Delta#phi(l,l)", kBlue);
TH1D *hvar_emuch_pl_dPhill_tty_muFDn_full_weighted =definevar1dHistogram("", xbinnum_dPhill, xbins_dPhill, "Particle-level #Delta#phi(l,l)", kBlue);
TH2D *hvar_emuch_migmtx_dPhill_tty_muFDn_full_weighted = definevar2dHistogram("", xbinnum_dPhill,   xbins_dPhill,  ybinnum_dPhill,  ybins_dPhill,  "Reconstruction-level #Delta#phi(l,l)", "Particle-level #Delta#phi(l,l)", kBlue);
//####
//------------------------------

//################################# Systematics

TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_pileup_UP = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_pileup_UP =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);

TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_pileup_DOWN = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_pileup_DOWN =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);



TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_photonSF_effIso_UP = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_photonSF_effIso_UP =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);


TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_photonSF_effIso_DOWN = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_photonSF_effIso_DOWN =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);




TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_photonSF_ID_UP = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_photonSF_ID_UP =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);


TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_photonSF_ID_DOWN = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_photonSF_ID_DOWN =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);






TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_leptonSF_EL_SF_Reco_UP = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_leptonSF_EL_SF_Reco_UP =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);


TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_leptonSF_EL_SF_Reco_DOWN = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_leptonSF_EL_SF_Reco_DOWN =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);





TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_leptonSF_EL_SF_Trigger_UP = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_leptonSF_EL_SF_Trigger_UP =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);


TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_leptonSF_EL_SF_Trigger_DOWN = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_leptonSF_EL_SF_Trigger_DOWN =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);







TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_leptonSF_EL_SF_ID_UP = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_leptonSF_EL_SF_ID_UP =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);


TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_leptonSF_EL_SF_ID_DOWN = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_leptonSF_EL_SF_ID_DOWN =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);





TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_leptonSF_EL_SF_Isol_UP = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_leptonSF_EL_SF_Isol_UP =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);


TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_leptonSF_EL_SF_Isol_DOWN = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_leptonSF_EL_SF_Isol_DOWN =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);





TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_jvt_UP = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_jvt_UP =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);


TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_jvt_DOWN = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_jvt_DOWN =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);






TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_extrapolation_UP = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_extrapolation_UP =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);


TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_extrapolation_DOWN = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_extrapolation_DOWN =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);




TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_extrapolation_from_charm_UP = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_extrapolation_from_charm_UP =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);


TH2D *hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_extrapolation_from_charm_DOWN = definevar2dHistogram("", xbinnum_5,   xbins_5,  ybinnum_5,  ybins_5,  "Reconstruction-level p_{T}(#gamma) [GeV]", "Particle-level p_{T}(#gamma) [GeV]", kBlue);

TH1D *hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_extrapolation_from_charm_DOWN =definevar1dHistogram("", xbinnum_5, xbins_5, "Reconstruction-level p_{T}(#gamma) [GeV]", kBlue);







//=======================


TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_pileup_UP = definevar2dHistogram("", xbinnum_min_dRly ,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_pileup_UP =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_pileup_DOWN = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_pileup_DOWN =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);







TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_photonSF_effIso_UP = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_photonSF_effIso_UP =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);


TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_photonSF_effIso_DOWN = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  xbinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_photonSF_effIso_DOWN =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);



TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_photonSF_ID_UP = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_photonSF_ID_UP =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_photonSF_ID_DOWN = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_photonSF_ID_DOWN =definevar1dHistogram("", xbinnum_min_dRly , xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);








TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_leptonSF_EL_SF_Reco_UP = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min}", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_leptonSF_EL_SF_Reco_UP =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_leptonSF_EL_SF_Reco_DOWN = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_leptonSF_EL_SF_Reco_DOWN =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);

//-------



TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_leptonSF_EL_SF_Trigger_UP = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_leptonSF_EL_SF_Trigger_UP =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);


TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_leptonSF_EL_SF_Trigger_DOWN = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_leptonSF_EL_SF_Trigger_DOWN =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);





//===

TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_leptonSF_EL_SF_ID_UP = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_leptonSF_EL_SF_ID_UP =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);


TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_leptonSF_EL_SF_ID_DOWN = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_leptonSF_EL_SF_ID_DOWN =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);



TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_leptonSF_EL_SF_Isol_UP = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_leptonSF_EL_SF_Isol_UP =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);


TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_leptonSF_EL_SF_Isol_DOWN = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_leptonSF_EL_SF_Isol_DOWN =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);


TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_jvt_UP = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min}", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_jvt_UP =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);


TH2D *hvar_emuch_migmtx_min_dRly_full_weighted_jvt_DOWN = definevar2dHistogram("", xbinnum_min_dRly,   xbins_min_dRly,  ybinnum_min_dRly,  ybins_min_dRly,  "Reconstruction-level #DeltaR(#gamma,l)_{min} ", "Particle-level #DeltaR(#gamma,l)_{min} ", kBlue);

TH1D *hvar_emuch_rec_min_dRly_full_weighted_jvt_DOWN =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "Reconstruction-level #DeltaR(#gamma,l)_{min} ", kBlue);





//######################################
//---------------
//   tty_pdf
//--------------
//ph_pt
//pdf weights

bool createRootFile{false};

//########################################################################################################################################
//DUAL PASS Method [https://twiki.cern.ch/twiki/bin/view/AtlasProtected/TopParticleLevel#Dual_Pass]
//###########################################################################################################################
//--------------------------------------------------------------
void matching_dualPass(std::string process){

        //assign to each histo a cloned histo to get its binning from it
        for(int i=1; i<= 109; i++){
            hvar_emuch_rec_ph_pt_tty_pdfweights_full_weighted[i]    = new TH1D(std::string("hvar_emuch_rec_ph_pt_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(),
                                                                      std::string("hvar_emuch_rec_ph_pt_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(), xbinnum_5, xbins_5);
            hvar_emuch_migmtx_ph_pt_tty_pdfweights_full_weighted[i] = new TH2D(std::string("hvar_emuch_migmtx_ph_pt_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(),
                                                                      std::string("hvar_emuch_migmtx_ph_pt_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(),
                                                                            xbinnum_5, xbins_5, ybinnum_5, ybins_5);
            hvar_emuch_rec_ph_eta_tty_pdfweights_full_weighted[i]    = new TH1D(std::string("hvar_emuch_rec_ph_eta_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(),
                                                                      std::string("hvar_emuch_rec_ph_eta_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(), xbinnum_eta, xbins_eta);
            hvar_emuch_migmtx_ph_eta_tty_pdfweights_full_weighted[i] = new TH2D(std::string("hvar_emuch_migmtx_ph_eta_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(),
                                                                      std::string("hvar_emuch_migmtx_ph_eta_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(),
                                                                            xbinnum_eta, xbins_eta, ybinnum_eta, ybins_eta);
            hvar_emuch_rec_min_dRly_tty_pdfweights_full_weighted[i]    = new TH1D(std::string("hvar_emuch_rec_min_dRly_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(),
                                                                      std::string("hvar_emuch_rec_min_dRly_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(), xbinnum_min_dRly, xbins_min_dRly);
            hvar_emuch_migmtx_min_dRly_tty_pdfweights_full_weighted[i] = new TH2D(std::string("hvar_emuch_migmtx_min_dRly_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(),
                                                                      std::string("hvar_emuch_migmtx_min_dRly_tty_pdfweights_full_weighted_PDF" + std::to_string(i)).c_str(),
                                                                            xbinnum_min_dRly, xbins_min_dRly, ybinnum_min_dRly, ybins_min_dRly);
	}


        for(int i=1; i<= 8; i++){
            hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_UP[i]    = new TH1D(std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_UP_index" + std::to_string(i)).c_str(), std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_UP_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5);
            hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_DOWN[i]    = new TH1D(std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_DOWN_index" + std::to_string(i)).c_str(), std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_DOWN_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5);


		 hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_UP[i]  = new TH2D(std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_UP_index" + std::to_string(i)).c_str(),std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_UP_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5, ybinnum_5, ybins_5);

            hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_DOWN[i]  = new TH2D(std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_DOWN_index" + std::to_string(i)).c_str(),std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_B_DOWN_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5, ybinnum_5, ybins_5);

        }


        for(int i=1; i<= 3; i++){
            hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_UP[i]    = new TH1D(std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_UP_index" + std::to_string(i)).c_str(), std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_UP_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5);
            hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_DOWN[i]    = new TH1D(std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_DOWN_index" + std::to_string(i)).c_str(), std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_DOWN_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5);


                 hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_UP[i]  = new TH2D(std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_UP_index" + std::to_string(i)).c_str(),std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_UP_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5, ybinnum_5, ybins_5);

            hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_DOWN[i]  = new TH2D(std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_DOWN_index" + std::to_string(i)).c_str(),std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_C_DOWN_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5, ybinnum_5, ybins_5);

// -----------------

            hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_UP[i]    = new TH1D(std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_UP_index" + std::to_string(i)).c_str(), std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_UP_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5);
            hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_DOWN[i]    = new TH1D(std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_DOWN_index" + std::to_string(i)).c_str(), std::string("hvar_emuch_rec_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_DOWN_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5);


                 hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_UP[i]  = new TH2D(std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_UP_index" + std::to_string(i)).c_str(),std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_UP_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5, ybinnum_5, ybins_5);
            
            hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_DOWN[i]  = new TH2D(std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_DOWN_index" + std::to_string(i)).c_str(),std::string("hvar_emuch_migmtx_ph_pt_full_weighted_bTagSF_DL1r_77_eigenvars_Light_DOWN_index" + std::to_string(i)).c_str(), xbinnum_5, xbins_5, ybinnum_5, ybins_5);

        }



        //Generating some random variable for data sampling
        std::random_device rd;  //Will be used to obtain a seed for the random number engine
//        std::mt19937 gen(rd()); //Standard mersenne_twister_engine seeded with rd()
        std::mt19937 gen(5323); //I am setting the seed manually to get the same sampling each time I run the code
        std::uniform_real_distribution<> dis(0.0, 1.0);

/*
		
		TFile *TrFile  = TFile::Open("/eos/user/b/bbatool/Nominal_Ntuple_June/ttgamma_nominal.root");
//		std::cout<<"starting "<<process<< " reco chain!!!!!"<<std::endl;
		TTree *tRL = (TTree*)TrFile -> Get("nominal_lj");
		std::cout<<"starting "<<process<< " truth chain!!!!!"<<std::endl;
		TTree *tPL = (TTree*)TrFile -> Get("PL_lj"); 
//		 TTree *tPL = (TTree*)TrFile -> Get("particleLevel"); 

*/



/*

//		TFile *TrFile_reco  = TFile::Open("/eos/user/a/arej/MCsignal_syst/slimmed_MC16_arej/v9.0_280420/ttgamma_SMEFT_reco.root");
//   		TFile *TrFile_part  = TFile::Open("/eos/user/a/arej/MCsignal_syst/slimmed_MC16_arej/v9.0_280420/ttgamma_SMEFT_truth.root");
//		TFile *TrFile_reco  = TFile::Open("/eos/user/a/arej/MCsignal_syst/slimmed_MC16_arej/v9.0_120620/ttgamma_NLO_prod/nominal.root");
//		TFile *TrFile_part  = TFile::Open("/eos/user/a/arej/MCsignal_syst/slimmed_MC16_arej/v9.0_120620/ttgamma_SMEFT_truth.root");

            std::cout<<"starting "<<process<< " reco chain!!!!!"<<std::endl;
                TTree *tRL = (TTree*)TrFile_reco -> Get("nominal_lj");
            std::cout<<"starting "<<process<< " truth chain!!!!!"<<std::endl;
             TTree *tPL = (TTree*)TrFile_part -> Get("PL_lj");
*/


/*

    TChain *tRL;

    TChain *tPL;

    tRL= new TChain("nominal");
    tPL= new TChain("particleLevel");
*/


/*

    TChain *tRL;

    TChain *tPL;

    tRL= new TChain("nominal", "nominal");
    tPL= new TChain("particleLevel", "particleLevel");


            std::cout<<"starting "<<process<< " reco chain!!!!!"<<std::endl;
//            tRL->Add(std::string("/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/ljets/mc16a_TOPQ1_" + process + ".root").c_str());
//            tRL->Add(std::string("/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/ljets/mc16d_TOPQ1_" + process + ".root").c_str());
//            tRL->Add(std::string("/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/ljets/mc16e_TOPQ1_" + process + "*.root").c_str());	

	     tRL->Add(std::string("/eos/home-b/bbatool/soft_link_newcuts/NLO_MC16e_" + process + ".root").c_str());
	     tRL->Add(std::string("/eos/home-b/bbatool/soft_link_newcuts/NLO_MC16d_" + process + ".root").c_str());
	     tRL->Add(std::string("/eos/home-b/bbatool/soft_link_newcuts/NLO_MC16a_" + process + ".root").c_str());

            std::cout<<"starting "<<process<< " paticle  chain!!!!!"<<std::endl;
//            tPL->Add(std::string("/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/ljets/mc16a_TOPQ1_" + process + ".root").c_str());
//            tPL->Add(std::string("/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/ljets/mc16d_TOPQ1_" + process + ".root").c_str());
//            tPL->Add(std::string("/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/ljets/mc16e_TOPQ1_" + process + "*.root").c_str()); 

             tPL->Add(std::string("/eos/home-b/bbatool/soft_link_newcuts/NLO_MC16e_" + process + ".root").c_str());
             tPL->Add(std::string("/eos/home-b/bbatool/soft_link_newcuts/NLO_MC16d_" + process + ".root").c_str());
             tPL->Add(std::string("/eos/home-b/bbatool/soft_link_newcuts/NLO_MC16a_" + process + ".root").c_str());


*/


	TFile *TrFile_reco  = TFile::Open("/eos/home-b/bbatool/soft_link_newcuts/EFTSM_MC16_full.root");
//	TFile *TrFile_part  = TFile::Open("/eos/user/b/bbatool/mini_ntuples_eft/ptag_4161_TRUTH3/412194_CtB_0_CtG_0_CtW.root");
//	TFile *TrFile_part  = TFile::Open("/eos/user/b/bbatool/mini_ntuples_eft/ptag_4161_TRUTH3/412202link.root");
	TFile *TrFile_part  = TFile::Open("/eos/user/b/bbatool/mini_ntuples_eft/4161ptag_updatedcuts_Truth3/4161ptag_412194_truth3.root");

            std::cout<<"starting "<<process<< " reco chain!!!!!"<<std::endl;
                TTree *tRL = (TTree*)TrFile_reco -> Get("nominal");
            std::cout<<"starting "<<process<< " truth chain!!!!!"<<std::endl;
             TTree *tPL = (TTree*)TrFile_part -> Get("particleLevel");




//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  Read data and MC histograms
//#############################
	std::cout<<" Problem going to happend here  "<<std::endl;
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
  //// Set branch addresses and branch pointers:
    // Create the hash tables that connect
    //    runNumber (x) eventNumber
    // to the tree entry number. A return code less than 0 indicated failure.
   ULong64_t       v_rec_eventNumber{0};
   UInt_t          v_rec_runNumber{0};
   TTreeIndex *tRLindex = new TTreeIndex(tRL,"runNumber", "eventNumber");
   tRL->SetTreeIndex(tRLindex);
   tRL->SetBranchAddress("runNumber",            &v_rec_runNumber);
   tRL->SetBranchAddress("eventNumber",          &v_rec_eventNumber);
   if (tRL->BuildIndex("runNumber", "eventNumber") < 0){
        std::cerr << "Could not build reco level index!" << std::endl;
        std::abort();
    }



   std::cout<<" Particle level entering  "<<std::endl; 
   ULong64_t       v_pl_eventNumber{0};
   UInt_t          v_pl_runNumber{0};
   TTreeIndex *tPLindex = new TTreeIndex(tPL,"runNumber", "eventNumber");
   tPL->SetTreeIndex(tPLindex);
   tPL->SetBranchAddress("runNumber",            &v_pl_runNumber);
   tPL->SetBranchAddress("eventNumber",          &v_pl_eventNumber);
    if (tPL->BuildIndex("runNumber", "eventNumber") < 0){
        std::cerr << "Could not build particle level index!" << std::endl;
        std::abort();
    }




   // Attach to reco level tree and loop to match from reco to particle level

    ULong64_t nRL_Only{0};
    ULong64_t nMatched_RL{0};

//............................................................
//--------Reconstructed variables-------------
int v_rec_el_Ninitial{0}, v_rec_el_Nfinal{0};
int v_rec_mu_Ninitial{0}, v_rec_mu_Nfinal{0};
int v_rec_el_final_nevents{0}, v_rec_mu_final_nevents{0};
Int_t v_rec_emu_2015{0};
Int_t v_rec_emu_2016{0};
Int_t v_rec_emu_2017{0};
Int_t v_rec_emu_2018{0};
Int_t v_rec_mujets_2015{0};
Int_t v_rec_mujets_2016{0};
Int_t v_rec_mujets_2017{0};
Int_t v_rec_mujets_2018{0};

//Event and run
Int_t           v_rec_event_njets{0};
Int_t           v_rec_event_nbjets70{0};
Int_t           v_rec_event_nbjets77{0};
Int_t           v_rec_event_nbjets85{0};

//Electron
   //Electron branches
   vector <float> *v_rec_el_pt{nullptr};
   vector <float> *v_rec_el_eta{nullptr};
   vector <float> *v_rec_el_phi{nullptr};
   vector <float> *v_rec_el_e{nullptr};
//Muon
std::vector <int> v_rec_good_mu;
   //Muon branches
   vector <float> *v_rec_mu_pt{nullptr};
   vector <float> *v_rec_mu_eta{nullptr};
   vector <float> *v_rec_mu_phi{nullptr};
   vector <float> *v_rec_mu_e{nullptr};

// Photon
//-------------------------------------------------------------
// Pointer must be initialized, otherwise seg. fault!!
std::vector <int> *v_rec_ph_good_index{new std::vector<int>};
std::vector <int> *v_rec_ph_true_category{new std::vector<int>};
//----------------------------------------------------------
   //Photon branches    
   vector <float> *v_rec_ph_pt{nullptr};
   vector <float> *v_rec_ph_eta{nullptr};
   vector <float> *v_rec_ph_phi{nullptr};
   vector <float> *v_rec_ph_e{nullptr};
   vector <float> *v_rec_ph_drlph{nullptr};
   vector <float> *v_rec_ph_drelph{nullptr};
   vector <float> *v_rec_ph_mlph_closest{nullptr};
   vector <char>  *v_rec_ph_iso_FCT{nullptr};
   vector <char>  *v_rec_ph_id_tight{nullptr};

// Jet
//std::vector <int> v_rec_good_jet;
   //Jet branches    
std::vector <float> *v_rec_jet_pt{nullptr};
std::vector <float> *v_rec_jet_eta{nullptr};
std::vector <float> *v_rec_jet_phi{nullptr};
std::vector <float> *v_rec_jet_e{nullptr};
// bJet
std::vector <int> v_rec_good_bjet;
   //bJet branches
//-------------------------------------------------------------
// Pointer must be initialized, otherwise seg. fault!!
std::vector  <char> *v_rec_jet_isbtagged_DL1r_77{new std::vector<char>};
std::vector  <char> *v_rec_jet_isbtagged_DL1r_85{new std::vector<char>};
std::vector  <char> *v_rec_jet_isbtagged_DL1r_70{new std::vector<char>};
// Overlap removal 
Char_t reco_event_in_overlap{0};

//-------------------------------------------------------------
//Weights
Float_t v_rec_weight_mc, v_rec_weight_pileup, v_rec_weight_leptonSF, v_rec_weight_jvt;
Float_t v_rec_weight_photonSF ;
Float_t v_rec_weight_bTagSF_DL1r_77 ;


//Event level
Char_t v_rec_event_is_emu_channel{0};
//Double_t v_rec_event_norm;
//Double_t v_rec_event_lumi; 
Float_t  v_rec_event_norm;
Float_t v_kfactor = 1.0 ; //kfactor for tty or wty
Float_t v_rec_event_lumi;
double dR_photon_elec ; 
//####### Systematics Weights

Float_t         v_rec_weight_pileup_UP;
Float_t         v_rec_weight_pileup_DOWN;
Float_t		v_rec_weight_photonSF_effIso_UP;
Float_t		v_rec_weight_photonSF_effIso_DOWN ;
Float_t 	v_rec_weight_photonSF_ID_UP ;
Float_t		v_rec_weight_photonSF_ID_DOWN;
Float_t		v_rec_weight_jvt_UP ;
Float_t		v_rec_weight_jvt_DOWN ;
Float_t		v_rec_weight_leptonSF_EL_SF_Trigger_UP;
Float_t		v_rec_weight_leptonSF_EL_SF_Trigger_DOWN ;
Float_t		v_rec_weight_leptonSF_EL_SF_Reco_UP;
Float_t		v_rec_weight_leptonSF_EL_SF_Reco_DOWN;
Float_t		v_rec_weight_leptonSF_EL_SF_ID_UP ;
Float_t		v_rec_weight_leptonSF_EL_SF_ID_DOWN;
Float_t		v_rec_weight_leptonSF_EL_SF_Isol_UP;
Float_t		v_rec_weight_leptonSF_EL_SF_Isol_DOWN;
vector<float>   *v_rec_weight_bTagSF_DL1r_77_eigenvars_B_UP{nullptr};
vector<float>   *v_rec_weight_bTagSF_DL1r_77_eigenvars_C_UP{nullptr};
vector<float>   *v_rec_weight_bTagSF_DL1r_77_eigenvars_Light_UP{nullptr};
vector<float>   *v_rec_weight_bTagSF_DL1r_77_eigenvars_B_DOWN{nullptr};
vector<float>   *v_rec_weight_bTagSF_DL1r_77_eigenvars_C_DOWN{nullptr};
vector<float>   *v_rec_weight_bTagSF_DL1r_77_eigenvars_Light_DOWN{nullptr};

Float_t         v_rec_weight_bTagSF_DL1r_77_extrapolation_UP;
Float_t         v_rec_weight_bTagSF_DL1r_77_extrapolation_DOWN;
Float_t         v_rec_weight_bTagSF_DL1r_77_extrapolation_from_charm_UP;
Float_t         v_rec_weight_bTagSF_DL1r_77_extrapolation_from_charm_DOWN;


//############

  tRL->SetBranchAddress("event_in_overlap",   &reco_event_in_overlap);
  tRL->SetBranchAddress("ejets_2015",             &v_rec_emu_2015);
  tRL->SetBranchAddress("ejets_2016",             &v_rec_emu_2016);
  tRL->SetBranchAddress("ejets_2017",             &v_rec_emu_2017);
  tRL->SetBranchAddress("ejets_2018",             &v_rec_emu_2018);


  tRL->SetBranchAddress("mujets_2015",             &v_rec_mujets_2015);
  tRL->SetBranchAddress("mujets_2016",             &v_rec_mujets_2016);
  tRL->SetBranchAddress("mujets_2017",             &v_rec_mujets_2017);
  tRL->SetBranchAddress("mujets_2018",             &v_rec_mujets_2018);

  tRL->SetBranchAddress("event_njets",          &v_rec_event_njets);
  tRL->SetBranchAddress("event_nbjets70",       &v_rec_event_nbjets70);
  tRL->SetBranchAddress("event_nbjets77",       &v_rec_event_nbjets77);
  tRL->SetBranchAddress("event_nbjets85",       &v_rec_event_nbjets85);
  tRL->SetBranchAddress("ph_pt",                &v_rec_ph_pt);
  tRL->SetBranchAddress("ph_eta",               &v_rec_ph_eta);
  tRL->SetBranchAddress("ph_phi",               &v_rec_ph_phi);
  tRL->SetBranchAddress("ph_e",                 &v_rec_ph_e);
  tRL->SetBranchAddress("ph_drlph_closest",             &v_rec_ph_drlph);
  tRL->SetBranchAddress("ph_mlph_closest",             &v_rec_ph_mlph_closest);
  tRL->SetBranchAddress("ph_good_index",        &v_rec_ph_good_index);
  tRL->SetBranchAddress("ph_true_category",     &v_rec_ph_true_category);
  tRL->SetBranchAddress("ph_iso_FCT",           &v_rec_ph_iso_FCT);
  tRL->SetBranchAddress("ph_id_tight",          &v_rec_ph_id_tight);
  tRL->SetBranchAddress("el_pt",                &v_rec_el_pt);
  tRL->SetBranchAddress("el_eta",               &v_rec_el_eta);
  tRL->SetBranchAddress("el_phi",               &v_rec_el_phi);
  tRL->SetBranchAddress("el_e",                 &v_rec_el_e);
  tRL->SetBranchAddress("mu_pt",                &v_rec_mu_pt);
  tRL->SetBranchAddress("mu_eta",               &v_rec_mu_eta);
  tRL->SetBranchAddress("mu_phi",               &v_rec_mu_phi);
  tRL->SetBranchAddress("mu_e",                 &v_rec_mu_e);
  tRL->SetBranchAddress("jet_pt",               &v_rec_jet_pt);
  tRL->SetBranchAddress("jet_eta",              &v_rec_jet_eta);
  tRL->SetBranchAddress("jet_phi",              &v_rec_jet_phi);
  tRL->SetBranchAddress("jet_e",                &v_rec_jet_e);
  tRL->SetBranchAddress("jet_isbtagged_DL1r_77", &v_rec_jet_isbtagged_DL1r_77);
  tRL->SetBranchAddress("jet_isbtagged_DL1r_85", &v_rec_jet_isbtagged_DL1r_85);
  tRL->SetBranchAddress("jet_isbtagged_DL1r_70", &v_rec_jet_isbtagged_DL1r_70);
  tRL->SetBranchAddress("weight_mc",            &v_rec_weight_mc);
  tRL->SetBranchAddress("weight_pileup",        &v_rec_weight_pileup);
  tRL->SetBranchAddress("weight_leptonSF",      &v_rec_weight_leptonSF);
  tRL->SetBranchAddress("weight_photonSF",      &v_rec_weight_photonSF);
  tRL->SetBranchAddress("weight_bTagSF_DL1r_77",     &v_rec_weight_bTagSF_DL1r_77);
  tRL->SetBranchAddress("weight_jvt",           &v_rec_weight_jvt);

/*
// Systematics
  tRL->SetBranchAddress("weight_pileup_UP",     &v_rec_weight_pileup_UP);
  tRL->SetBranchAddress("weight_pileup_DOWN",           &v_rec_weight_pileup_DOWN);

  tRL->SetBranchAddress("weight_photonSF_effIso_UP", &v_rec_weight_photonSF_effIso_UP);
  tRL->SetBranchAddress("weight_photonSF_effIso_DOWN", &v_rec_weight_photonSF_effIso_DOWN); 
  tRL->SetBranchAddress("weight_photonSF_ID_UP",	&v_rec_weight_photonSF_ID_UP);
  tRL->SetBranchAddress("weight_photonSF_ID_DOWN",	&v_rec_weight_photonSF_ID_DOWN);
  tRL->SetBranchAddress("weight_jvt_UP", 	&v_rec_weight_jvt_UP);
  tRL->SetBranchAddress("weight_jvt_DOWN",	&v_rec_weight_jvt_DOWN);
  tRL->SetBranchAddress("weight_leptonSF_EL_SF_Trigger_UP", &v_rec_weight_leptonSF_EL_SF_Trigger_UP);
  tRL->SetBranchAddress("weight_leptonSF_EL_SF_Trigger_DOWN", &v_rec_weight_leptonSF_EL_SF_Trigger_DOWN);
  tRL->SetBranchAddress("weight_leptonSF_EL_SF_Reco_UP",	&v_rec_weight_leptonSF_EL_SF_Reco_UP);
  tRL->SetBranchAddress("weight_leptonSF_EL_SF_Reco_DOWN",	&v_rec_weight_leptonSF_EL_SF_Reco_DOWN);
  tRL->SetBranchAddress("weight_leptonSF_EL_SF_ID_UP",		&v_rec_weight_leptonSF_EL_SF_ID_UP);
  tRL->SetBranchAddress("weight_leptonSF_EL_SF_ID_DOWN",	&v_rec_weight_leptonSF_EL_SF_ID_DOWN);
  tRL->SetBranchAddress("weight_leptonSF_EL_SF_Isol_UP",	&v_rec_weight_leptonSF_EL_SF_Isol_UP);
  tRL->SetBranchAddress("weight_leptonSF_EL_SF_Isol_DOWN",	&v_rec_weight_leptonSF_EL_SF_Isol_DOWN);

  tRL->SetBranchAddress("weight_bTagSF_DL1r_77_eigenvars_B_up",      &v_rec_weight_bTagSF_DL1r_77_eigenvars_B_UP);
  tRL->SetBranchAddress("weight_bTagSF_DL1r_77_eigenvars_B_down",      &v_rec_weight_bTagSF_DL1r_77_eigenvars_B_DOWN);
  tRL->SetBranchAddress("weight_bTagSF_DL1r_77_eigenvars_C_up",      &v_rec_weight_bTagSF_DL1r_77_eigenvars_C_UP);
  tRL->SetBranchAddress("weight_bTagSF_DL1r_77_eigenvars_C_down",      &v_rec_weight_bTagSF_DL1r_77_eigenvars_C_DOWN);
  tRL->SetBranchAddress("weight_bTagSF_DL1r_77_eigenvars_Light_up",      &v_rec_weight_bTagSF_DL1r_77_eigenvars_Light_UP);
  tRL->SetBranchAddress("weight_bTagSF_DL1r_77_eigenvars_Light_down",      &v_rec_weight_bTagSF_DL1r_77_eigenvars_Light_DOWN);
  tRL->SetBranchAddress("weight_bTagSF_DL1r_77_extrapolation_up",      &v_rec_weight_bTagSF_DL1r_77_extrapolation_UP);
  tRL->SetBranchAddress("weight_bTagSF_DL1r_77_extrapolation_down",      &v_rec_weight_bTagSF_DL1r_77_extrapolation_DOWN);
  tRL->SetBranchAddress("weight_bTagSF_DL1r_77_extrapolation_from_charm_up",      &v_rec_weight_bTagSF_DL1r_77_extrapolation_from_charm_UP);
  tRL->SetBranchAddress("weight_bTagSF_DL1r_77_extrapolation_from_charm_down",      &v_rec_weight_bTagSF_DL1r_77_extrapolation_from_charm_DOWN);

*/
//  tRL->SetBranchAddress("event_is_emu_channel", &v_rec_event_is_emu_channel);
  tRL->SetBranchAddress("event_norm",          &v_rec_event_norm);
  tRL->SetBranchAddress("event_lumi",          &v_rec_event_lumi);
//  if(process == "ttgamma_nominal" || process == "Wty_nominal_emuonly.412120" || process == "Wty_nominal_emuonly.412006")
//      tRL->SetBranchAddress("event_norm",          &v_rec_event_norm);
//............................................................
//--------Truth variables-------------

int v_pl_el_Ninitial{0}, v_pl_el_Nfinal{0};
int v_pl_mu_Ninitial{0}, v_pl_mu_Nfinal{0};
int v_pl_el_final_nevents{0}, v_pl_mu_final_nevents{0};
Int_t v_pl_emu_2015{0};
Int_t v_pl_emu_2016{0};
Int_t v_pl_emu_2017{0};
Int_t v_pl_emu_2018{0};
Int_t v_pl_mujets_2015{0};
Int_t v_pl_mujets_2016{0};

//Electron
   //Electron branches
   vector <int> v_pl_el; // *v_pl_el_eta{nullptr}, *v_pl_el_phi{nullptr}, *v_pl_el_e{nullptr};
   vector <float> *pl_el_pt{nullptr} ; vector <float> *pl_el_eta{nullptr} ; vector <float> *pl_el_phi{nullptr} ; vector <float> *pl_el_e{nullptr} ;  

//Muon
   //Muon branches
   vector <float> *pl_mu_pt{nullptr}, *pl_mu_eta{nullptr}, *pl_mu_phi{nullptr}, *pl_mu_e{nullptr};
   vector <int> v_pl_mu ;
// Photon
   //Photon branches    
   vector<int> v_pl_ph; // vector<float>  *v_pl_ph_eta{nullptr};  vector<float> *v_pl_ph_phi{nullptr};
   vector <float> *pl_ph_pt{nullptr} ; vector <float> *pl_ph_eta{nullptr} ; vector <float> *pl_ph_phi{nullptr} ; vector <float>*pl_ph_e{nullptr} ;

   Float_t v_pl_ph_m{0.0};
   Char_t v_pl_ph_isIso{0};
//JET Branches 
   vector <int> v_pl_jet; // *v_pl_jet_eta{nullptr}, *v_pl_jet_phi{nullptr}, *v_pl_jet_e{nullptr};
   vector <float> *pl_jet_pt{nullptr} ; vector <float> *pl_jet_eta{nullptr} ; vector <float> *pl_jet_phi{nullptr} ; vector <float> *pl_jet_e{nullptr} ;

//B-jets

  vector<int>     *pl_jet_nGhosts_bHadron{nullptr};
  vector<int>     v_pl_bjet;


Float_t v_pl_b_from_t_pt{0.0};
Float_t v_pl_b_from_t_eta{0.0};
Float_t v_pl_b_from_t_phi{0.0};
Float_t v_pl_b_from_t_m{0.0};
Float_t v_pl_b_from_tbar_pt{0.0};
Float_t v_pl_b_from_tbar_eta{0.0};
Float_t v_pl_b_from_tbar_phi{0.0};
Float_t v_pl_b_from_tbar_m{0.0};


Int_t           v_pl_ejets;
Int_t           v_pl_mujets;

Int_t           pass_pl_ejets; 
//weights
Float_t v_pl_weight_mc = 0 ; //{0.0} ;
std::vector <float> *v_pl_mc_generator_weights{nullptr};
Float_t v_pl_weight_pileup = 1 ; // {0.0} ;
//event is emu
Char_t v_pl_MC_tty_is_emu_channel{0};
Float_t v_pl_event_norm  = 1. ; //{0.0};
std::vector <float> *v_pl_event_norm_vector{nullptr};

//  tPL->SetBranchAddress("event_norm",                           &v_pl_event_norm);
  tPL->SetBranchAddress("el_pt",                      &pl_el_pt);
  tPL->SetBranchAddress("el_eta",                      &pl_el_eta);
  tPL->SetBranchAddress("el_phi",                      &pl_el_phi);
  tPL->SetBranchAddress("el_e",                      &pl_el_e);

  tPL->SetBranchAddress("mu_pt",                      &pl_mu_pt);
  tPL->SetBranchAddress("mu_eta",                      &pl_mu_eta);
  tPL->SetBranchAddress("mu_e",                      &pl_mu_e);
  tPL->SetBranchAddress("mu_phi",                      &pl_mu_phi);

  tPL->SetBranchAddress("PL_ejets",                      &v_pl_ejets);
  tPL->SetBranchAddress("PL_mujets",                     &v_pl_mujets);

  tPL->SetBranchAddress("ph_pt",                      &pl_ph_pt);
  tPL->SetBranchAddress("ph_eta",                     &pl_ph_eta);
  tPL->SetBranchAddress("ph_phi",                     &pl_ph_phi);
  tPL->SetBranchAddress("ph_e",                     &pl_ph_e);

  tPL->SetBranchAddress("jet_pt",                      &pl_jet_pt);
  tPL->SetBranchAddress("jet_eta",                     &pl_jet_eta);
  tPL->SetBranchAddress("jet_phi",                     &pl_jet_phi);
  tPL->SetBranchAddress("jet_e",			&pl_jet_e);
  tPL->SetBranchAddress("jet_nGhosts_bHadron",                     &pl_jet_nGhosts_bHadron);
 
  tPL->SetBranchAddress("weight_mc",            &v_pl_weight_mc);
//  tPL->SetBranchAddress("mc_generator_weights",            &v_pl_mc_generator_weights);
//  tPL->SetBranchAddress("weight_pileup",            &v_pl_weight_pileup);

//       ParticleLevel ParticleTree;
       //No. of events in reco and particle tree
       int nEntriestRL{0}; 
       int nEntriestPL{0}; 
       //Reco level variables
       int initialNevents{0};
      double initialNevents_weighted = 0;
       int ejetsNevents{0};
       int emuReco2015{0};
       int emuReco2016{0};
       int emuReco2017{0};
       int emuReco2018{0};
       int photonCategory{0};
       int photonOrigin{0};
       int onePhotonNevents{0};
       int isoPhotonNevents{0};
       int tightPhotonNevents{0};
       int atLeast1JetNevents{0};
       int atLeast4JetNevents{0};
       int exactly2JetNevents{0};
       int atLeast1BjetNevents{0};
       int ttgamma_events {0} ;
       int hfake_events {0};
       int efake_events {0};
       int atLeast2BjetNevents{0};
       int exactly2BjetNevents{0};
       int dRlph10Nevents{0};
       int dRlphNevents{0};
       double reco_weight = 0 ;
       double reco_pt = 0 ;
       double pl_pt = 0 ;
       double reco_weight_negative = 0 ; 
      double reco_weight_positive = 0 ;

       double reco_weight_negative_fid = 0 ;
      double reco_weight_positive_fid = 0 ;

      double part_weight_negative = 0 ;
	double part_weight_positive = 0 ;
       double reco_weight_reco  = 0 ;
       double reco_split_weight = 0 ;
       double reco_split_weight_1 = 0 ;	
       double reco_split_weight_mu = 0 ;
       double reco_weight_tty_muRUp{0.0};
       double reco_weight_tty_muRDn{0.0};
       double reco_weight_tty_muFUp{0.0};
       double reco_weight_tty_muFDn{0.0};
       double reco_weight_tty_pdfweights[109]{0.0};
       const int reco_weight_tty_pdfweights_size = sizeof(reco_weight_tty_pdfweights)/sizeof(double); 
	float  totalevents_1  = 0 ;
       float  truth_weight  = 0 ; 
	float  truth_weight_allgenerated_2  = 0 ;
	float  truth_weight_allgenerated_1  = 0 ;
       float  truth_weight_allgenerated  = 0 ;
        float pl_lepton_event_mu = 0 ; 
	float pl_lepton_event_elec = 0 ;
	float pl_photon_event = 0 ;
	float pl_jet_event = 0 ;
	float pl_bjet_event = 0 ;
	float pl_dR_cut = 0 ;
	float pl_dR_cut_1 = 0 ;
	float mass_cut = 0 ;

        float rec_lepton_event_mu = 0 ;
        float rec_lepton_event_elec = 0 ;
        float rec_photon_event = 0 ;
        float rec_jet_event = 0 ;
        float rec_bjet_event = 0 ;
        float rec_dR_cut = 0 ;
	float rec_dR_cut_1 = 0 ;
        float mass_cut_elec  = 0 ;


        float rec_photon_event_mu = 0 ;
        float rec_jet_event_mu = 0 ;
        float rec_bjet_event_mu = 0 ;
        float rec_dR_cut_mu = 0 ;



       double truth_split_weight{0.0};
       double truth_weight_tty_muRUp{0.0};
       double truth_weight_tty_muRDn{0.0};
       double truth_weight_tty_muFUp{0.0};
       double truth_weight_tty_muFDn{0.0};
       double truth_weight_tty_pdfweights[109]{0.0};
       const int truth_weight_tty_pdfweights_size = sizeof(truth_weight_tty_pdfweights)/sizeof(double); 
       //---------------------------
       //      lumi of diff. campaigns
       //------------------------------  
       //event_lumi   
       double event_lumiMC16a{36207.660};//in pb^-1 from mini-ntuples v3.0_emu_SR AND v5.0_emu_SR
       double event_lumiMC16d{44307.398};//in pb^-1 from mini-ntuples v3.0_emu_SR AND v5.0_emu_SR
       double event_lumiMC16e{58450.101};//in pb^-1 from mini-ntuples v5.0_emu_SR
       double recoWeightedNevents{0.0};
       double truthWeightedNevents{0.0};
       //Particle level variables
       int eventCategoryNevents{0};
       int elANDmuNevents{0};
       int plEventisEMU{0};
       int photonPt20Eta237Nevents{0};
       int lepFromTopPt25Eta25Nevents{0};
       int lepFromTopBarPt25Eta25Nevents{0};
       int bFromTopPt25Eta25{0};
       int bFromTopBarPt25Eta25{0};
       int dRlepFromTopANDy10{0};
       int dRlepFromTopBarANDy10{0}; 
       int dRlepFromTopANDy04{0};
       int dRlepFromTopBarANDy04{0}; 
       int dRleplep04{0};
       int dRbFromTopbFromTopBar04{0};
       int dRlepFromTopbFromTop04{0};
       int dRlepFromTopBarbFromTopBar04{0};      
       int dRlepFromTopbFromTopBar04{0}; 
       int dRlepFromTopBarbFromTop04{0};
       int dRbFromTopBarANDy04{0};
       int dRbFromTopANDy04{0};
 
       int dRrecphPartph03{0};
       int dRrecElPartEl03{0};
       int dRrecMuPartMu03{0};

       int initialRecoNevents{0};

       int initialPLNevents{0};
       int finalPLNevents{0};
       int finalPLNevents_ph_pt25{0};
       int finalPLNevents_lep_pt30{0};
       int finalPLNevents_bjet_pt40{0};
       int finalPLNevents_Etmiss20{0};
       int finalPLNevents_dRly04{0};
       int finalPLNevents_dRly10{0};
       int finalPLNevents_dRll04{0};
       int finalPLNevents_dRbb04{0};
       int finalPLNevents_dRlb04{0};
       int finalPLNevents_theory_all_cuts{0};
       int finalPLNevents_final_cuts{0};

       double passrecANDpassplNEvents{0.0};
       double passrecANDpassplWeightedEvents{0.0};

    double total_v_rec_weight_pileup_UP{0.0};
    double total_v_rec_weight_pileup_DOWN{0.0};

    double total_v_rec_weight_photonSF_effIso_UP{0.0};
    double total_v_rec_weight_photonSF_effIso_DOWN{0.0};

    double total_v_rec_weight_photonSF_ID_UP{0.0};
    double total_v_rec_weight_photonSF_ID_DOWN{0.0} ;
    
    double total_v_rec_weight_jvt_UP{0.0};
    double total_v_rec_weight_jvt_DOWN{0.0};

    double total_v_rec_weight_leptonSF_EL_SF_Reco_UP{0.0};
    double total_v_rec_weight_leptonSF_EL_SF_Reco_DOWN{0.0};

    double total_v_rec_weight_leptonSF_EL_SF_ID_UP{0.0};
    double total_v_rec_weight_leptonSF_EL_SF_ID_DOWN{0.0};

    double total_v_rec_weight_leptonSF_EL_SF_Isol_UP{0.0};
    double total_v_rec_weight_leptonSF_EL_SF_Isol_DOWN{0.0};

    double total_v_rec_weight_leptonSF_EL_SF_Trigger_UP{0.0};
    double total_v_rec_weight_leptonSF_EL_SF_Trigger_DOWN {0.0} ;

    double total_v_rec_weight_bTagSF_DL1r_77_B_UP{0.0};
    double total_v_rec_weight_bTagSF_DL1r_77_B_DOWN{0.0};
    double total_v_rec_weight_bTagSF_DL1r_77_C_UP{0.0};
    double total_v_rec_weight_bTagSF_DL1r_77_C_DOWN{0.0};
    double total_v_rec_weight_bTagSF_DL1r_77_Light_UP{0.0};
    double total_v_rec_weight_bTagSF_DL1r_77_Light_DOWN{0.0};

   double total_v_rec_weight_bTagSF_DL1r_77_extrapolation_UP{0.0};
   double total_v_rec_weight_bTagSF_DL1r_77_extrapolation_DOWN{0.0};

   double total_v_rec_weight_bTagSF_DL1r_77_extrapolation_from_charm_UP{0.0};
   double total_v_rec_weight_bTagSF_DL1r_77_extrapolation_from_charm_DOWN{0.0};
   double totalevents = 0 ; 

    // Matching Particle level to Reco level
    // First Pass
    nEntriestRL= tRL->GetEntries(); //Before matching reco lvl to particle lvl
    nEntriestPL= tPL->GetEntries(); //Before matching reco lvl to particle lvl
    std::cout<<"nEntriestRL: "<<nEntriestRL<<" , nEntriestPL: "<<nEntriestPL<<std::endl;


    bool testing{false};
//#########################################################
//#########  Particle Level  #########################


    // 2905000
    for(Long64_t ievent=0; ievent<tPL->GetEntries(); ++ievent){
        tPL->GetEntry(ievent);
	bool passpl_emu  = false ;
///////////////////////////////////////////////////
//          Particle Level
//////////////////////////////////////////////////

//	cout  << " total evnts are "  << tPL->GetEntries()  << endl;
                double v_data_lumi = 0 ;
		double m_el_ph  = 0 ; 
		double dR_gamma_elec = 0;
		double dR_gamma_muon = 0 ;

/*
                 if (v_pl_runNumber  == 284500 )
                { v_data_lumi  =  (event_lumiMC16a) ; }
                    else  if (v_pl_runNumber  == 300000  )
                     { v_data_lumi = (event_lumiMC16d) ;  }
                     else  if (v_pl_runNumber  == 310000)
                     {v_data_lumi = (event_lumiMC16e) ;  }
                        else { v_data_lumi = 0 ; }
*/


//	truth_weight_allgenerated  = 1 ;
//	totalevents = totalevents + truth_weight_allgenerated  ; 
	truth_weight_allgenerated_1 =  1 ; // v_pl_weight_mc   ; 
	truth_weight_allgenerated =  v_pl_weight_mc * v_pl_weight_pileup  ;
	truth_weight_allgenerated_2 = v_pl_event_norm *  v_pl_weight_mc * v_pl_weight_pileup  ;
//  truth_weight_allgenerated = (v_pl_event_norm *  v_pl_weight_mc * v_pl_weight_pileup * (v_data_lumi)) ;
//	truth_weight_allgenerated  = 1 ;
	totalevents = totalevents + truth_weight_allgenerated ;
//	totalevents_1  = totalevents_1  + truth_weight_allgenerated_1  ;

	h_v_rec_weight_norm_reco -> Fill (totalevents) ;
                TLorentzVector TLorph;
                TLorentzVector TLorEl;
		TLorentzVector TLormu;
		TLorentzVector TLorJet;
		TLorentzVector TLorelec ;
		TLorentzVector TLorelectron_photon ;  //double dR_gamma_elec = 0;
//                if  ( (v_pl_ejets == 1) or ( v_pl_mujets ==1) ) 
//{
/*
		if  (v_pl_ejets == 1)
		{
                v_pl_el.clear () ;
                for (int el = 0 ; el < pl_el_pt->size () ; el ++ )
                {
                if (  ( (pl_el_pt->at(el)) > 25000. ) && ( (std::fabs(pl_el_eta->at(el))) < 2.5) )
                {  v_pl_el.push_back(el);
		}
		}
		}
*/

/*
		if (v_pl_mujets ==1)
		{		
                v_pl_mu.clear () ;
                for (int mu = 0 ; mu < pl_mu_pt->size () ; mu++ )
                {
                if (  ( (pl_mu_pt->at(mu)) > 25000. ) && ( (std::fabs(pl_mu_eta->at(mu))) < 2.5) )
                {  v_pl_mu.push_back(mu);
		}
		}
		}


*/
		/*
		v_pl_jet.clear() ;// v_pl_bjet.clear();
	        for (int jet = 0 ; jet < pl_jet_pt->size () ; jet ++ )
                {
                if (  ( pl_jet_pt->at(jet) > 25000. )&& ( std::fabs(pl_jet_eta->at(jet)) < 2.5) )
                {  v_pl_jet.push_back(jet);
		}
		}
		*/

		v_pl_ph.clear();
		 for (int photon = 0 ; photon < pl_ph_pt->size () ; photon ++ )
                {
                if (  ( pl_ph_pt->at(photon) > 20000. ) && ( (std::fabs(pl_ph_eta->at(photon)) > 0 && std::fabs(pl_ph_eta->at(photon)) <= 1.37 ) || (std::fabs(pl_ph_eta->at(photon)) > 1.52 && std::fabs(pl_ph_eta->at(photon)) < 2.37) ) )
                {  v_pl_ph.push_back(photon);

		// selecting jets with their kinematics and distance to photon		

                v_pl_jet.clear() ;// v_pl_bjet.clear();
		TLorph.SetPtEtaPhiE(pl_ph_pt->at(v_pl_ph.at(0)), pl_ph_eta->at(v_pl_ph.at(0)), pl_ph_phi->at(v_pl_ph.at(0)), pl_ph_e->at(v_pl_ph.at(0)));
                for (int jet = 0 ; jet < pl_jet_pt->size () ; jet ++ )
                {
                if (  ( pl_jet_pt->at(jet) > 25000. )&& ( std::fabs(pl_jet_eta->at(jet)) < 2.5) )
                { TLorJet.SetPtEtaPhiE(pl_jet_pt->at(jet), pl_jet_eta->at(jet), pl_jet_phi->at(jet), pl_jet_e->at(jet));
		double dR_gamma_jet = TLorph.DeltaR(TLorJet) ;
		if (dR_gamma_jet >= 0.4)
		{	
		  v_pl_jet.push_back(jet);
		}
                }
                }


                if  (v_pl_ejets == 1)
                {
                v_pl_el.clear () ;
                for (int el = 0 ; el < pl_el_pt->size () ; el ++ )
                {
                if (  ( (pl_el_pt->at(el)) > 25000. ) && ( (std::fabs(pl_el_eta->at(el))) < 2.5) )
                {
		TLorEl.SetPtEtaPhiE(pl_el_pt->at(el), pl_el_eta->at(el), pl_el_phi->at(el), pl_el_e->at(el));
                TLorelectron_photon = TLorEl + TLorph ;
                m_el_ph = TLorelectron_photon.M() ;
		dR_gamma_elec = TLorph.DeltaR(TLorEl) ;
	  	v_pl_el.push_back(el);
                }
                }
                }

                if (v_pl_mujets ==1)
                {
                v_pl_mu.clear () ;
                for (int mu = 0 ; mu < pl_mu_pt->size () ; mu++ )
                {
                if (  ( (pl_mu_pt->at(mu)) > 25000. ) && ( (std::fabs(pl_mu_eta->at(mu))) < 2.5) )
                {
		TLormu.SetPtEtaPhiE(pl_mu_pt->at(mu), pl_mu_eta->at(mu), pl_mu_phi->at(mu), pl_mu_e->at(mu));	
		dR_gamma_muon = TLorph.DeltaR(TLormu) ;
		  v_pl_mu.push_back(mu);
                }
                }
                }

		}
                }
		v_pl_bjet.clear();
                for (int b = 0; b < pl_jet_nGhosts_bHadron -> size () ; b ++)
                {
                if (  pl_jet_nGhosts_bHadron->at(b) != 0 )
                v_pl_bjet.push_back(b); 
		}
//}

	if (v_pl_mujets ==1)
	pl_lepton_event_mu  = pl_lepton_event_mu + truth_weight_allgenerated ;

	if ((v_pl_ejets == 1))
	pl_lepton_event_elec = pl_lepton_event_elec + truth_weight_allgenerated ;

	if (v_pl_ph.size() == 1 )
	{
	pl_photon_event = pl_photon_event  + truth_weight_allgenerated ;
	if ( v_pl_jet.size() >= 4)
	{
	pl_jet_event = pl_jet_event  + truth_weight_allgenerated  ;	
	if (v_pl_bjet.size() >= 1)
	{
	pl_bjet_event = pl_bjet_event  + truth_weight_allgenerated  ;
	}

	}
	}	



//if ( ((v_pl_ejets == 1)  or (v_pl_mujets ==1)  ) &&  ( v_pl_el.size() == 1 or  v_pl_mu.size() == 1 )  && (v_pl_ph.size() == 1 ) && ( v_pl_jet.size() >= 4) && v_pl_bjet.size() >= 1)
if ( (((v_pl_ejets == 1) && (v_pl_el.size() == 1) && (abs(m_el_ph - 91.188) > 5.) && (dR_gamma_elec >= 1.0) ) || ( (v_pl_mujets ==1) && ( v_pl_mu.size() == 1 )&& (dR_gamma_muon >= 1.0) )) && (v_pl_ph.size() == 1 ) && ( v_pl_jet.size() >= 4) && ( v_pl_bjet.size() >= 1) )
{

/*
		TLorph.SetPtEtaPhiE(pl_ph_pt->at(v_pl_ph.at(0)), pl_ph_eta->at(v_pl_ph.at(0)), pl_ph_phi->at(v_pl_ph.at(0)), pl_ph_e->at(v_pl_ph.at(0)));
		if (v_pl_ejets == 1)
                {
		TLorEl.SetPtEtaPhiE(pl_el_pt->at(v_pl_el.at(0)), pl_el_eta->at(v_pl_el.at(0)), pl_el_phi->at(v_pl_el.at(0)), pl_el_e->at(v_pl_el.at(0)));
                TLorelectron_photon = TLorEl + TLorph ;
                m_el_ph = TLorelectron_photon.M() ;
		
		if (abs(m_el_ph - 91.188) > 5.) 
		{mass_cut = mass_cut + truth_weight_allgenerated ;	
		pass_pl_ejets = 1 ;	

		}
	else { pass_pl_ejets  = 0 ;
		}	
		}
		if (v_pl_mujets ==1)
		{TLorEl.SetPtEtaPhiE(pl_mu_pt->at(v_pl_mu.at(0)), pl_mu_eta->at(v_pl_mu.at(0)), pl_mu_phi->at(v_pl_mu.at(0)), pl_mu_e->at(v_pl_mu.at(0))); }

		if ((pass_pl_ejets  == 1 ) or (v_pl_mujets))
                {
		TLorJet.SetPtEtaPhiE(pl_jet_pt->at(v_pl_jet.at(0)), pl_jet_eta->at(v_pl_jet.at(0)), pl_jet_phi->at(v_pl_jet.at(0)), pl_jet_e->at(v_pl_jet.at(0)));
		//TLorEl.SetPtEtaPhiE(pl_el_pt->at(v_pl_el.at(0)), pl_el_eta->at(v_pl_el.at(0)), pl_el_phi->at(v_pl_el.at(0)), pl_el_e->at(v_pl_el.at(0)));
		double dR_gamma_jet = TLorph.DeltaR(TLorJet) ;
		if(dR_gamma_jet >= 0.4)
		{
		double dR_gamma_elec = TLorph.DeltaR(TLorEl) ;
                if(dR_gamma_elec > 1.0)
                {passpl_emu  = true ;
		dR_photon_elec = dR_gamma_elec ;
		pl_dR_cut  = pl_dR_cut + truth_weight_allgenerated  ;
		pl_dR_cut_1  = pl_dR_cut_1 + truth_weight_allgenerated_1  ;
		h_v_rec_weight_norm_particle -> Fill (pl_dR_cut ) ;
		}
		} // dR jet
		} 
		else
		{passpl_emu = false;
		dR_photon_elec = 0;
		}

		*/
        totalevents_1  = totalevents_1  + truth_weight_allgenerated_1  ;
passpl_emu = true; 
}
else
{passpl_emu = false; 
//hvar_emuch_pl_ph_pt_full_weighted_false->Fill(pl_ph_pt->at(0)/1000., truth_weight_allgenerated); 

}


////////////////////////////////////
//        Filling Histograms
///////////////////////////////////
             if(passpl_emu){
		double v_data_lumi = 0 ;
                 if (v_pl_runNumber  == 284500 )
                { v_data_lumi  =  (event_lumiMC16a) ; }
                    else  if (v_pl_runNumber  == 300000  ) 
                     { v_data_lumi = (event_lumiMC16d) ;  } 
                     else  if (v_pl_runNumber  == 310000)
                     {v_data_lumi = (event_lumiMC16e) ;  } 
			else { v_data_lumi = 0 ; }

	truth_weight  = 1 ;
//	truth_weight =   v_pl_weight_mc * v_pl_weight_pileup ; 
	truth_weight = (v_pl_event_norm *  v_pl_weight_mc * v_pl_weight_pileup  ) ; // * (event_lumiMC16a + event_lumiMC16d +event_lumiMC16e)) ;
//	h_v_rec_weight_norm_particle -> Fill (truth_weight) ; 
//	truth_weight  = 1 ; 

	h_v_part_weight_particle  -> Fill (truth_weight);


           hvar_emuch_pl_ph_pt_full->Fill((pl_ph_pt->at(v_pl_ph.at(0)))/1000.);


            hvar_emuch_pl_ph_pt_full_weighted->Fill((pl_ph_pt->at(v_pl_ph.at(0)))/1000., truth_weight);
            hvar_emuch_pl_ph_eta_full -> Fill (std::fabs(pl_ph_eta->at(v_pl_ph.at(0))), truth_weight );

            hvar_emuch_pl_ph_pt_full_weighted_1->Fill((pl_ph_pt->at(v_pl_ph.at(0)))/1000., truth_weight_allgenerated_1);
            hvar_emuch_pl_ph_eta_full_1 -> Fill (std::fabs(pl_ph_eta->at(v_pl_ph.at(0))), truth_weight_allgenerated_1 );
		hvar_emuch_pl_ph_pt_full_weighted_2->Fill((pl_ph_pt->at(v_pl_ph.at(0)))/1000., truth_weight_allgenerated_2);
		hvar_emuch_pl_ph_pt_full_weighted_3->Fill((pl_ph_pt->at(v_pl_ph.at(0)))/1000., truth_weight_allgenerated);

	   hvar_emuch_pl_min_dRly_full_weighted -> Fill (dR_photon_elec, truth_weight );
//	h_v_part_weight_pt -> Fill (truth_weight);
	h_v_part_weight_eta -> Fill (truth_weight);	
	h_v_part_weight_norm -> Fill (truth_weight);


            if (truth_weight < 0 )
                {
                part_weight_negative = part_weight_negative + 1 ;
                }
                else {
                part_weight_positive = part_weight_positive + 1 ;
                }


            pl_pt = ((pl_ph_pt->at(v_pl_ph.at(0)))/1000.);  
            if(pl_pt < 25 && pl_pt >= 20 )
            h_v_part_weight_pt -> SetBinContent(1,truth_weight) ;
            if(pl_pt < 30 && pl_pt >= 25 )
            h_v_part_weight_pt -> SetBinContent(2,truth_weight) ;
            if(pl_pt < 35 && pl_pt >= 30 )
            h_v_part_weight_pt -> SetBinContent(3,truth_weight) ;
            if(pl_pt < 40 && pl_pt >= 35 )
            h_v_part_weight_pt -> SetBinContent(4,truth_weight) ;
            if(pl_pt < 47 && pl_pt >= 40 )
            h_v_part_weight_pt -> SetBinContent(5,truth_weight) ;
            if(pl_pt < 55 && pl_pt >= 47 )
            h_v_part_weight_pt -> SetBinContent(6,truth_weight) ;
            if(pl_pt < 70 && pl_pt >= 55 )
            h_v_part_weight_pt -> SetBinContent(7,truth_weight) ;
            if(pl_pt < 85 && pl_pt >= 70 )
            h_v_part_weight_pt -> SetBinContent(8,truth_weight) ;
            if(pl_pt < 132 && pl_pt >= 85 )
            h_v_part_weight_pt -> SetBinContent(9,truth_weight) ;
            if(pl_pt < 180 && pl_pt >= 132 )
            h_v_part_weight_pt -> SetBinContent(10,truth_weight) ;
            if(pl_pt < 300 && pl_pt >= 180 )
            h_v_part_weight_pt -> SetBinContent(11,truth_weight) ;
            if(pl_pt <= 500 && pl_pt >= 300 )
            h_v_part_weight_pt -> SetBinContent(12,truth_weight) ;



 // point to be noted	
		//std::cout<<" Step 1 has been finished ==   "<<std::endl;

         }

}//for() eventLoop 











//#########################################################
//#########  END OF PARTON LOOP #########################
std::cout << " Getting int to RECO =========== " << std::endl;
//#########################################################
//#########  START OF RECO LOOP #########################




std::cout << "program done  and initialNevents_weighted = " <<  initialNevents_weighted  << endl; 

//#################################################################################
////#########  START OF RECO CORRESPONDING TO PARTON LOOP #########################






std::cout<<"+++++++++++++++++++++++++++++"<<std::endl;
std::cout<<"        "<<process<<"        "<<std::endl;
std::cout<<"+++++++++++++++++++++++++++++"<<std::endl;

std::cout<<"+++++++++++++++++++++++++++++"<<std::endl;
std::cout<<"+++++++++++++++++++++++++++++"<<std::endl;
cout << " reco_weight_negative_fid  = " <<   reco_weight_negative << endl;
cout << " reco_weight_positive_fid  = " <<   reco_weight_positive << endl;

cout << " reco_weight_negative_reco  = " <<   reco_weight_negative_fid << endl;
cout << " reco_weight_positive_reco  = " <<   reco_weight_positive_fid << endl;



cout << " part_weight_negative  = " <<   part_weight_negative << endl;
cout << " part_weight_positive  = " <<   part_weight_positive << endl;
std::cout<<"+++++++++++++++++++++++++++++"<<std::endl;
std::cout<<"+++++++++++++++++++++++++++++"<<std::endl;


cout << " rec_lepton_event_elec  =  "  << rec_lepton_event_elec  << endl; 
cout << " rec_photon_event  = " << rec_photon_event << endl; 
cout << " rec_jet_event  = " <<  rec_jet_event  << endl; 
cout << " rec_bjet_event  = " << rec_bjet_event  << endl; 
cout << " rec_dR_cut  = " << rec_dR_cut  << endl; 
cout << " rec_dR_cut_1  = " << rec_dR_cut_1  << endl; 

cout << " mass_cut_elec = "  << mass_cut_elec  << endl;


std::cout<<"+++++++++++++ MUon channel ++++++++++++++++"<<std::endl;

cout << " rec_lepton_event_mu  = " <<  rec_lepton_event_mu  << endl;
cout << " rec_photon_event_mu  = " << rec_photon_event_mu << endl;
cout << " rec_jet_event_mu  = " <<  rec_jet_event_mu  << endl;
cout << " rec_bjet_event_mu  = " << rec_bjet_event_mu  << endl;
cout << " rec_dR_cut_mu  = " << rec_dR_cut_mu  << endl;

std::cout<<"+++++++++++++++++++++++++++++"<<std::endl;






cout << " pl_lepton_event_mu  = " <<  pl_lepton_event_mu  << endl; 
cout << " pl_lepton_event_elec = " << pl_lepton_event_elec  << endl; 
cout << " pl_photon_event  = " << pl_photon_event  << endl;
cout << " pl_jet_event  = "  << pl_jet_event  << endl;
cout << " pl_bjet_event = " << pl_bjet_event << endl;
cout << "mass cut  = " <<  mass_cut << endl; 
cout << " pl_dR_cut  = "  <<  pl_dR_cut  << endl; 
cout << " pl_dR_cut_1  = "  <<  pl_dR_cut_1  << endl;
cout << " totalevents  = " << totalevents << endl; 
cout << " totalevents raw  = " << totalevents_1 << endl; 





//###########################################################

//////////////////////////////
// CANVASES
/////////////////////////////
//                                               "55-70", "70-85", "85-135", "135-180", "180-300"};
std::vector<const char*> ph_pt_bins_titles  = {"20-25", "25-30", "30-35", "35-40", "40-47", "47-55", 
                                               "55-70", "70-85", "85-132", "132-180", "180-300"};
std::vector<const char*> ph_eta_bins_titles = {"0.0-0.2","0.2-0.4","0.4-0.6","0.6-0.8","0.8-1.0",
                                                 "1.0-1.3","1.3-1.6","1.6-2.0", "2.0-2.3", "2.3-2.7", "2.7-5.0"};
std::vector<const char*> min_dRly_bins_titles = {"1.0-1.2", "1.2-1.4", "1.4-1.6", "1.6-1.8","1.8-2.0", "2.0-2.2", "2.2-2.4", "2.4-2.6", "2.6-6.0"};

std::vector<const char*> dEtall_bins_titles = {"0.0-0.3","0.3-0.6","0.6-0.9","0.9-1.2",
                                               "1.2-1.5", "1.5-1.8", "1.8-2.2", "2.2-5.0"};
std::vector<const char*> dPhill_bins_titles = {"0.0-0.6","0.6-1.2","1.2-1.6","1.6-1.9", "1.9-2.2",
                                               "2.2-2.4","2.4-2.6","2.6-2.8", "2.8-3.0", "3.0-3.14"};




DrawCanvas1D(hvar_emuch_pl_ph_pt_full_weighted, "h_ph_ptNominal_ljet_truth_full_weighted_for_test_" + process, process); // just here 
DrawCanvas1D(hvar_emuch_pl_ph_eta_full,"h_ph_etaNominal_ljet_truth_full", process); // truth _eta

DrawCanvas1D(hvar_emuch_pl_ph_pt_full_weighted_1, "h_ph_ptNominal_ljet_truth_full_second_weighted_for_test_" + process, process); // just here 
DrawCanvas1D(hvar_emuch_pl_ph_pt_full_weighted_2, "h_ph_ptNominal_ljet_truth_full_three_weighted_for_test_" + process, process); // just here
DrawCanvas1D(hvar_emuch_pl_ph_pt_full_weighted_3, "h_ph_ptNominal_ljet_truth_full_one_weighted_for_test_" + process, process);
DrawCanvas1D(hvar_emuch_pl_ph_eta_full_1,"h_ph_etaNominal_ljet_truth_second_full", process); // truth _eta



DrawCanvas1D(hvar_emuch_pl_min_dRly_full_weighted, "h_ph_dRlyNominal_ljet_truth_full", process);




//histos for tty_nominal or Wty_nominal
if(process == "ttgamma_nominal"){
DrawCanvas1D(h_v_part_weight_particle, "particle_weight", process) ;

DrawCanvas1D(h_v_rec_weight_norm_particle, "fiducialevents", process) ;
//DrawCanvas1D(h_v_part_weight_eta, "part_weight_eta" , process) ;
DrawCanvas1D(h_v_part_weight_pt,  "part_weight_pt",process) ;
DrawCanvas1D(h_v_part_weight_norm, "weight_norm_part", process) ;
}







} //matching_dualPass() 

//....................
//Some Functions
//........................................................................

// Returning a normalized 2d histogram w.r.t. reco-level 
TH2D *normalizeReco(const TH2D *h){
return recoNormalizedHisto(h, columnSum(h));
}

// Calculation of sum of each column and returning all of these sums in one vector
std::vector<double> columnSum(const TH2D *h){
int     bin{-1};
double  binContent{0.0};
double  columnSum{0.0};
std::vector<double> vecColumnSum;
//Getting sum of EACH reco-lelvel column individually
for(int ibinx=1; ibinx <= h->GetNbinsX(); ibinx++){
    // Getting sum of ONE reco-lelvel column
    for(int ibiny=1; ibiny <= h->GetNbinsY(); ibiny++){
        // Getting binContent and binError and storing them in arrays
        bin        = h->GetBin(ibinx,ibiny);      // The GetBin starts with(1,1) so take care that any iteration MUST start from 1
        binContent = h->GetBinContent(bin);
        //sum of each column
        columnSum+= binContent;
    }
    //putting the sum of each column as an element (of an array) directly after getting out of the "ibinx" loop
      vecColumnSum.push_back(columnSum);
    //setting 'coulmnSum' to zero to be used in the next loop of "ibiny"
    columnSum= 0;
}
return vecColumnSum;
}

// Calculation of probabilities w.r.t reoc-level columns and assign
// them to a 2d histo
TH2D *recoNormalizedHisto(const TH2D *h, std::vector<double> vecColumnSum){
int     binNominal{-1};
double  binNominalContent{0.0};
double  recoProbPerBin{0.0};
TH2D    *hRecoNormalized= static_cast<TH2D*>(h->Clone());  // hRecoNormalized has to be initialized to an existing histo
                              //, otherwise I can not GetBin(ibinx,ibiny) [Segmentation Error]
int     binNormalized{-1};
for(int ibinx=1; ibinx<= h->GetNbinsX(); ibinx++){
    for(int ibiny=1; ibiny<= h->GetNbinsY(); ibiny++){
        binNominal        = h->GetBin(ibinx,ibiny);      // The GetBin starts with(1,1) so take care that any iteration MUST start from 1
        binNominalContent = h->GetBinContent(binNominal);
        binNormalized     = hRecoNormalized->GetBin(ibinx,ibiny);      // The GetBin starts with(1,1) so take care that any iteration MUST start from 1
        if(vecColumnSum.size() <= h->GetNbinsX()){  // MUST make sure size is correct, otherwise out-of-scope [segemntation error]
            //If pecertnage of purity is < 0.5% remove these bins
            if((100.0 * binNominalContent / vecColumnSum.at(ibinx-1)) < 0.5)
                hRecoNormalized->SetBinContent(binNormalized, 0.0);
            else hRecoNormalized->SetBinContent(binNormalized, 100.0 * binNominalContent / vecColumnSum.at(ibinx-1));                            
        }
              }
}
return hRecoNormalized;
}



// Returning a normalized 2d histogram w.r.t. truth-level 
TH2D *normalizeTruth(const TH2D *h){
return truthNormalizedHisto(h, rowSum(h));
}

// Calculation of sum of each row and returning all of these sums in one vector
std::vector<double> rowSum(const TH2D *h){
int     bin{-1};
double  binContent{0.0};
double  rowSum{0.0};
std::vector<double> vecRowSum;
// Getting sum of ONE truth-lelvel row
for(int ibiny=1; ibiny <= h->GetNbinsY(); ibiny++){
    //Getting sum of EACH truth-lelvel row individually
    for(int ibinx=1; ibinx <= h->GetNbinsX(); ibinx++){
        // Getting binContent and binError and storing them in arrays
        bin        = h->GetBin(ibinx,ibiny);      // The GetBin starts with(1,1) so take care that any iteration MUST start from 1
        binContent = h->GetBinContent(bin);
        //sum of each row
        rowSum+= binContent;
    }
    //putting the sum of each row as an element (of an array) directly after getting out of the "ibinx" loop
      vecRowSum.push_back(rowSum);
    //setting 'coulmnSum' to zero to be used in the next loop of "ibiny"
    rowSum= 0;
}
return vecRowSum;
}

// Calculation of probabilities w.r.t truth-level rows and assign
// them to a 2d histo
TH2D *truthNormalizedHisto(const TH2D *h, std::vector<double> vecRowSum){
int     binNominal{-1};
double  binNominalContent{0.0};
double  truthProbPerBin{0.0};
TH2D    *hTruthNormalized = static_cast<TH2D*>(h->Clone());  // hRecoNormalized has to be initialized to an existing histo
                              //, otherwise I can not GetBin(ibinx,ibiny) [Segmentation Error]
int     binNormalized{-1};
for(int ibiny=1; ibiny<= h->GetNbinsY(); ibiny++){
    for(int ibinx=1; ibinx<= h->GetNbinsX(); ibinx++){
        binNominal        = h->GetBin(ibinx,ibiny);      // The GetBin starts with(1,1) so take care that any iteration MUST start from 1
        binNominalContent = h->GetBinContent(binNominal);
        binNormalized     = hTruthNormalized->GetBin(ibinx,ibiny);      // The GetBin starts with(1,1) so take care that any iteration MUST start from 1
        if(vecRowSum.size() <= h->GetNbinsY()){  // MUST make sure size is correct, otherwise out-of-scope [segemntation error]
        hTruthNormalized->SetBinContent(binNormalized, 100.0 * binNominalContent / vecRowSum.at(ibiny-1));                            
        }
              }
}
return hTruthNormalized;
}

/*
// Drawing 1D canvas
void DrawCanvasTGraphAsymmErrors(TGraphAsymmErrors *gr, TString hname, std::string process){
TFile *f = new TFile();
if(!createRootFile)
f = new TFile(std::string("PL4_emu_mc16ade_" + process + ".root").c_str(),"RECREATE");
else f = new TFile(std::string("PL4_emu_mc16ade_" + process + ".root").c_str(),"UPDATE");
createRootFile = true;
gr->Write(hname);
f->Close();
delete f;
TCanvas *c =new TCanvas("c",hname, 0, 0, 600, 600);
c->cd();
//gStyle->SetPalette(51);
gr->SetMarkerColor(4);
gr->SetMarkerStyle(21);
gr->Draw("AP");
//Removing the color palette on the right side of the pad
//h->GetZaxis()->SetLabelSize(0);
c->SaveAs(hname+".pdf");
c->SaveAs(hname+".C");
delete c;
}
*/

void DrawCanvasTProfile(TProfile *h, TString hname, std::string process){
TFile *f = new TFile();
if(!createRootFile)
f = new TFile(std::string("PL1_412194_ptag4161_newcuts_" + process + ".root").c_str(),"RECREATE");
else f = new TFile(std::string("PL1_412194_ptag4161_newcuts_" + process + ".root").c_str(),"UPDATE");
createRootFile = true;
h->Write(hname);
f->Close();
delete f;
TCanvas *c =new TCanvas("c",hname, 0, 0, 600, 600);
c->cd();
h->Draw("hCOLZ");
c->SaveAs(hname+".pdf");
c->SaveAs(hname+".C");
delete c;
}



// Drawing 1D canvas
void DrawCanvas1D(TH1D *h, TString hname, std::string process){
TFile *f = new TFile();
if(!createRootFile)
f = new TFile(std::string("PL1_412194_ptag4161_newcuts_" + process + ".root").c_str(),"RECREATE");
else f = new TFile(std::string("PL1_412194_ptag4161_newcuts_" + process + ".root").c_str(),"UPDATE");
createRootFile = true;
h->Write(hname);
f->Close();
delete f;
TCanvas *c =new TCanvas("c",hname, 0, 0, 600, 600);
c->cd();
//gStyle->SetPalette(51);
h->Draw("hCOLZ");
//Removing the color palette on the right side of the pad
//h->GetZaxis()->SetLabelSize(0);
c->SaveAs(hname+".pdf");
c->SaveAs(hname+".C");
delete c;
}

//Drawing 2D canvas
void DrawCanvas2D(TH2D *h, TString hname, std::vector<const char *> bins_titles, std::string process){
#ifdef __CINT__
    gROOT->LoadMacro("AtlasUtils.C");
    gROOT->LoadMacro("AtlasStyle.C");
    gROOT->LoadMacro("AtlasLabels.C");
#endif
    SetAtlasStyle();

TFile *f = new TFile();
if(!createRootFile)
f = new TFile(std::string("PL1_412194_ptag4161_newcuts_" + process + ".root").c_str(),"RECREATE");
else f = new TFile(std::string("PL1_412194_ptag4161_newcuts_" + process + ".root").c_str(),"UPDATE");
createRootFile = true;
h->Write(hname);
f->Close();
delete f;
}

/*

// Drawing TProfile canvas
void DrawCanvasTProfile(TProfile *h, TString hname, std::string process){
TFile *f = new TFile();
if(!createRootFile)
f = new TFile(std::string("PL4_emu_mc16ade_" + process + ".root").c_str(),"RECREATE");
else f = new TFile(std::string("PL4_emu_mc16ade_" + process + ".root").c_str(),"UPDATE");
createRootFile = true;
h->Write(hname);
f->Close();
delete f;
TCanvas *c =new TCanvas("c",hname, 0, 0, 600, 600);
c->cd();
//gStyle->SetPalette(51);
h->Draw("hCOLZ");
//Removing the color palette on the right side of the pad
//h->GetZaxis()->SetLabelSize(0);
c->SaveAs(hname+".pdf");
c->SaveAs(hname+".C");
delete c;
}


//Drawing 2D canvas
void DrawCanvas2DdifferentBinning(TH2 *h, TString hname, std::string process){
TH2D * h_new= new TH2D("",  "",  h->GetNbinsX(),   0,   h->GetNbinsX(),   h->GetNbinsX(), 0,  h->GetNbinsX()); 
for(int ibinx=1; ibinx <= h->GetNbinsY(); ibinx++){
    for(int ibiny=1; ibiny <= h->GetNbinsX(); ibiny++){
    h_new->SetBinContent(h_new->GetBin(ibinx, ibiny), h->GetBinContent(h->GetBin(ibinx, ibiny)));
   }
}
TFile *f = new TFile();
if(!createRootFile)
f = new TFile(std::string("PL4_emu_mc16ade_" + process + ".root").c_str(),"RECREATE");
else f = new TFile(std::string("PL4_emu_mc16ade_" + process + ".root").c_str(),"UPDATE");
createRootFile = true;
h_new->Write(hname);
f->Close();
delete f;
#ifdef __CINT__
    gROOT->LoadMacro("AtlasUtils.C");
    gROOT->LoadMacro("AtlasStyle.C");
    gROOT->LoadMacro("AtlasLabels.C");
#endif
    SetAtlasStyle();

TCanvas *c =new TCanvas("c",hname, 0, 0, 600, 600);
//h_new->GetXaxis()->LabelsOption("d"); //tilt down labels
h_new->GetXaxis()->LabelsOption("v"); //draw labels vertical
h_new->GetXaxis()->SetLabelSize(0.05);

h_new->GetXaxis()->CenterLabels(1);
h_new->GetXaxis()->SetTitle(h->GetXaxis()->GetTitle());
h_new->GetXaxis()->SetTitleSize(0.06);
h_new->GetXaxis()->SetTitleOffset(1.25);
h_new->GetYaxis()->CenterLabels(1);

h_new->GetYaxis()->SetLabelSize(0.06);
h_new->GetYaxis()->SetTitle(h->GetYaxis()->GetTitle());
h_new->GetYaxis()->SetTitleSize(0.06);
h_new->GetYaxis()->SetTitleOffset(1.35);
//h_new->SetStats(0);      // No statistics box

//h_new->GetZaxis()->SetLabelSize(0.06);
//h_new->GetZaxis()->SetTitle("%");
//h_new->GetZaxis()->SetTitleOffset(0.001);
gPad->SetRightMargin(0.15); //give room for Zaxis to be shown
gStyle->SetPaintTextFormat("4.0f"); //how much floating point
//gStyle->SetPalette(kCMYK);
//TColor::InvertPalette(); //invert COLZ
h_new->SetFillColor(0);
h_new->SetMarkerColor(0);
h_new->SetMarkerSize(1.8);

//++++++++++++++++++++++++++
//must draw histo before ATLAS labels or any text
h_new->Draw("TEXTCOLZ");
//++++++++++++++++++++++++++
//ATLASLabel(0.2, 0.85, "Simulation Internal");
ATLASLabel(0.2, 0.85, "Simulation Preliminary");
   TLatex *   tex = new TLatex(0.5,0.5,"");
tex = new TLatex(0.2,0.8,"#sqrt{s} = 13 TeV");
tex->SetNDC();
   tex->SetTextFont(4);
   tex->SetTextSize(30);
   tex->SetLineWidth(2);
   tex->Draw();
      tex = new TLatex(0.2,0.75,"e#mu");
tex->SetNDC();
   tex->SetTextFont(4);
   tex->SetTextSize(30);
   tex->SetLineWidth(2);
   tex->Draw();

//ATLASLabel(0.16, 0.96, "Simulation Work in progress");

//Removing the color palette on the right side of the pad
//h_new->GetZaxis()->SetLabelSize();
//h_new->GetZaxis()->SetRangeUser(0, 100);
c->SaveAs(hname+".pdf");
c->SaveAs(hname+".C");
delete c;
}



// Saving array of 1D histos (e.g. pdf weights)
void SaveArrayOfHistograms1D(TH1D h[], std::string levelType, std::string process){
TFile *f = new TFile();
if(!createRootFile)
f = new TFile(std::string("tty_PDF_histos.root").c_str(),"RECREATE");
else f = new TFile(std::string("tty_PDF_histos.root").c_str(),"UPDATE");
createRootFile = true;
for(int i=1; i <= 109; i++){
    if(levelType == "rec")
        h[i].Write(std::string("h_rec_PDF"+ std::to_string(i)).c_str());
    else if(levelType == "pl")
        h[i].Write(std::string("h_pl_PDF"+ std::to_string(i)).c_str());
}
f->Close();
delete f;
}

// Saving array of 2D histos (e.g. pdf weights)
void SaveArrayOfHistograms2D(TH2D *h[], std::string levelType, std::string process){
TFile *f = new TFile();
if(!createRootFile)
f = new TFile(std::string("tty_PDF_histos.root").c_str(),"RECREATE");
else f = new TFile(std::string("tty_PDF_histos.root").c_str(),"UPDATE");
createRootFile = true;
for(int i=1; i <= 109; i++)
    h[i]->Write(std::string("h2_migmtx_PDF"+ std::to_string(i)).c_str());
f->Close();
delete f;
}

*/



//Function for 1-D histograms
TH1D * define1dHistogram(TString hname, int nbins, double min, double max, TString xtitle, int color = kBlue)
{
 TH1D *h = new TH1D(hname, hname, nbins, min, max);
 h->Sumw2();
 h->GetXaxis()->SetTitle(xtitle);
 h->GetXaxis()->SetTitleOffset(1.20);
 h->GetYaxis()->SetTitle("Entries");
 h->GetYaxis()->SetTitleOffset(1.20);
 h->SetLineColor(color);
 h->SetLineWidth(2.);
 return h;
} 






//Function for 1-D variant histograms
TH1D * definevar1dHistogram(TString hname, int xbinnum_5, double xbins_5[], TString xtitle, int color = kBlue)
{
 TH1D *h = new TH1D(hname, hname, xbinnum_5, xbins_5);
 h->Sumw2();
 h->GetXaxis()->SetTitle(xtitle);
 h->GetXaxis()->SetTitleOffset(1.20);
 h->SetLineColor(color);
 h->SetLineWidth(2.);
 return h;
}


//TH1D *h_emuch_rec_ph_pt_largeBins_weighted = new TH1D("h_emuch_rec_ph_pt_largeBins_weighted", "Reconstruction-level p_{T}(#gamma)", 280, 20, 500);
//TProfile *hvar_emuch_pl_ph_pt_largeBins_res_tprofile  = new TProfile("hvar_emuch_pl_ph_pt_largeBins_res_tprofile", "ph_pt resolution", 56, 20, 500, -6, 6, "s");

/*
TProfile * defineVarProfile(TString hname, int xbinnum_5, double xbins_5[], int ybinnum_5,double ybins_5[] , TString xtitle,TString ytitle, int color = kBlue)
{
 TProfile *h = new TProfile(hname, hname, xbinnum_5, xbins_5, ybinnum_5, ybins_5, " ");
// h->Sumw2();
// h->GetXaxis()->SetTitle(xtitle);
// h->GetXaxis()->SetTitleOffset(1.20);
// h->GetYaxis()->SetTitle(ytitle);
// h->GetYaxis()->SetTitleOffset(1.20);
// h->SetLineColor(color);
// h->SetLineWidth(2.);
 return h;
}
*/

//Function for 2-D histograms
TH2D * define2dHistogram(TString hname, int nxbins, double xmin, double xmax, int nybins, double ymin, double ymax, TString xtitle,TString ytitle, int color = kBlue)
{
 TH2D *h = new TH2D(hname, hname, nxbins, xmin, xmax, nybins, ymin, ymax);
 h->Sumw2();
 h->GetXaxis()->SetTitle(xtitle);
 h->GetXaxis()->SetTitleOffset(1.20);
 h->GetYaxis()->SetTitle(ytitle);
 h->GetYaxis()->SetTitleOffset(1.20);
 h->SetLineColor(color);
 h->SetLineWidth(2.);
 return h;
} 
//Function for 2-D variant histograms
TH2D * definevar2dHistogram(TString hname, int xbinnum_5, double xbins_5[], int ybinnum_5,double ybins_5[] , TString xtitle,TString ytitle, int color = kBlue)
{
 TH2D *h = new TH2D(hname, hname, xbinnum_5, xbins_5, ybinnum_5, ybins_5);
 h->Sumw2();
 h->GetXaxis()->SetTitle(xtitle);
 h->GetXaxis()->SetTitleOffset(1.20);
 h->GetYaxis()->SetTitle(ytitle);
 h->GetYaxis()->SetTitleOffset(1.20);
 h->SetLineColor(color);
 h->SetLineWidth(2.);
 return h;
}



void addOverflow(TH1D *h)
{
  UInt_t entries = h->GetEntries();
  //add the overflow to the last bin
  Int_t nbinsx = h->GetNbinsX();
  Double_t overflow = h->GetBinContent(nbinsx+1);
  Double_t sum = h->GetBinContent(nbinsx) + overflow;
  h->SetBinContent( nbinsx, sum);
  //set the overflow bin to zero
  h->SetBinContent( nbinsx+1, 0);
  //restore the number of entries
  h->SetEntries(entries);
}

void addUnderflow(TH1D *h)
{
  UInt_t entries = h->GetEntries();
  //add the underflow to the first bin
  Double_t underflow = h->GetBinContent(0);
  Double_t sum = h->GetBinContent(1) + underflow;
  h->SetBinContent( 1, sum);
  //set the underflow bin to zero
  h->SetBinContent( 0, 0);
  //restore the number of entries
  h->SetEntries(entries);
}

void addOverflow2D(TH2D *h)
{
  UInt_t entries = h->GetEntries();
  //add the overflow to the last bin
  Int_t nbinsx = h->GetNbinsX();
  Int_t nbinsy = h->GetNbinsY();
  Double_t overflowx = h->GetBinContent(nbinsx+1, nbinsy);
  Double_t overflowy = h->GetBinContent(nbinsx, nbinsy+1);
  Double_t overflowdiagonal = h->GetBinContent(nbinsx+1, nbinsy+1);
  Double_t sum = h->GetBinContent(nbinsx, nbinsy) + overflowx + overflowy + overflowdiagonal;
  h->SetBinContent( nbinsx, nbinsy, sum);
  //set the overflow bin to zero
  h->SetBinContent( nbinsx+1, nbinsy, 0);
  h->SetBinContent( nbinsx, nbinsy+1, 0);
  h->SetBinContent( nbinsx+1, nbinsy+1, 0);
  //restore the number of entries
  h->SetEntries(entries);
}

void addUnderflow2D(TH2D *h)
{
  UInt_t entries = h->GetEntries();
  Double_t underflowx        = h->GetBinContent(0, 1);
  Double_t underflowy        = h->GetBinContent(1, 0);
  Double_t underflowdiagonal = h->GetBinContent(0, 0);
  Double_t sum = h->GetBinContent(1, 1) + underflowx + underflowy + underflowdiagonal;
  h->SetBinContent( 1, 1, sum);
  //set the overflow bin to zero
  h->SetBinContent( 0, 1, 0);
  h->SetBinContent( 1, 0, 0);
  h->SetBinContent( 0, 0, 0);
  //restore the number of entries
  h->SetEntries(entries);
}

//Calc. stress weights
double getStressWeight(std::string variableName, Float_t VariableValue, double factor){
    double weight = 0.0;

    if(variableName == "ph_pt"){
        for(int i=0; i< (sizeof(xbins_5)/sizeof(Float_t)-1); i++){
            int j = i+1;
            if (VariableValue >= xbins_5[i] && VariableValue < xbins_5[j] ){
                weight = 1.0 + (factor *  ( (100 - (( xbins_5[i] + xbins_5[j] ) /2.0 ) ) / 300));  //weight = 1 + factor * ( (100 - binCenter) / 300)  
            }
        }
    }


    return weight;   
}

//Add different MC histos
TH1D *addMChistos(TH1D * h_hfake, TH1D * h_efake, TH1D * h_prompt_y, TH1D * h_Wty, TH1D * h_other_tty, TH1D * h_tty){
    TH1D * h_MC = (TH1D*) h_hfake->Clone();
           h_MC->Add(h_efake);
           h_MC->Add(h_prompt_y);
           h_MC->Add(h_Wty);
           h_MC->Add(h_other_tty);
           h_MC->Add(h_tty);
    return h_MC;
}


double getStressWeightDataMC(std::string variableName, Float_t VariableValue, double factor, TH1D *h_data, TH1D *h_MC){
    double weight = 0.0;

    if(variableName == "ph_pt"){
        for(int i=0; i< (sizeof(xbins_5)/sizeof(Float_t)-1); i++){
            int j = i+1;
            if (VariableValue >= xbins_5[i] && VariableValue < xbins_5[j] ){
                weight = 1.0 + (factor *  ( ( h_data->GetBinContent(j) - h_MC->GetBinContent(j)) / h_data->GetBinContent(j) ) );  //weight = 1 + factor * ( (data - MC) / MC)  
            }
        }
    }


    return weight;   
}

//---main function---------------------------------------------------
   int main(int argc, const char *argv[]){
      std::string  process =  argv[1];
      matching_dualPass(process);
      return 0;
   } 
