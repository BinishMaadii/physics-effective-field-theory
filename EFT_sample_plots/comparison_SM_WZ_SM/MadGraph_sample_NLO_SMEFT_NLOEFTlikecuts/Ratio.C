TCanvas *c1 = new TCanvas("c1","Shower_Shape_Variables",800,800);

#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <math.h>
#include <TH1D.h>
#include <THStack.h>


//  void plot(TString obs,TString title,TString dir){
    void Ratio()
{
  gROOT->SetStyle("Plain");       // Switches off the ROOT default style
  gPad->UseCurrentStyle();        // this makes everything black and white,
  gROOT->ForceStyle();            // forces the style chosen above to be used,
  c1->Range(-1.335008,-1154.067,1.331658,9580.143);
  c1->SetFillColor(0);
  c1->SetBorderMode(0);
  c1->SetBorderSize(2);
  c1->SetTickx(1);
  c1->SetTicky(1);
  c1->SetLeftMargin(0.12);
  c1->SetRightMargin(0.12);
  c1->SetFrameBorderMode(0);
  c1->SetFrameBorderMode(0);



bool CtW = false;
bool CtW_1_8  = false;
bool CtW_1_4 = false;
bool CtW_0_9 = false;
bool CtW_1_2 = false; // does not exist yet
bool CtW_1_0 = false;
bool CtW_1_6 = false; 

bool CtG = false;
bool CtG_0_04 = false; 
bool CtG_0_03 = false;
bool CtG_0_02 = false; 
bool CtG_0_01 = false;


bool CtB = true;
bool CtB_4_6 = true; 
bool CtB_3_6 = false;
bool CtB_2_6 = false;
bool CtB_1_6 = false; // does not exist yet
bool CtB_0_6 = false;



bool ph_pt = true;
bool ph_eta = false;
bool jet_dR = false;
bool lep_dR = false;
bool bjet_dR = false ;



TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/CtW_again/combine_validationsample/SMEFT/SM_ph_pt_CtG_10k_events.root");

TFile *SM  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/CtW_again/combine_validationsample/NLO_prod/NLO_prod_ph_pt_CtG_10k_events.root");


TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/CtW_again/combine_validationsample/SMEFT/SM_ph_pt_CtG_10k_events.root");




/*
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/CtW_again/combine_validationsample/SMEFT/SM_ph_eta_CtG_10k_events.root");

TFile *SM  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/CtW_again/combine_validationsample/NLO_prod/NLO_prod_ph_eta_CtG_10k_events.root");
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/CtW_again/combine_validationsample/SMEFT/SM_ph_eta_CtG_10k_events.root");
*/



//===============================




//---------------------


//============================
/*
if (CtW_1_8)
{
TFile *EFT  = new TFile("/eos/user/b/bbatool/EFT_sample_plots/CtB_0_CtG_0_CtW_n1/unfoldinputs/build/PL7_nokfactor_emu_mc16ade_ttgamma_nominal.root");
TFile *EFT_p  = new TFile("/eos/user/b/bbatool/EFT_sample_plots/CtB_0_CtG_0_CtW_p1/unfoldinputs/build/PL7_nokfactor_emu_mc16ade_ttgamma_nominal.root");
}
*/

/*

if(CtW_0_9)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtW_EFT_n_1.6_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtW_EFT_p_1.6_100K_time.root");
}

if(CtW_1_4)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtW_EFT_n_1.4_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtW_EFT_p_1.4_100K_time.root");
}

if(CtW_1_2)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtW_EFT_n_1.2_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtW_EFT_p_1.2_100K_time.root");
}

if(CtW_1_0)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtW_EFT_n_1.0_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtW_EFT_p_1.0_100K_time.root");
}

*/
//===============================================


/*
if(CtG)
{
if(CtG_0_04)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtG_EFT_n_0.04_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtG_EFT_p_0.04_100K_time.root");
}

if(CtG_0_03)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtG_EFT_n_0.03_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtG_EFT_p_0.03_100K_time.root");
}

if(CtG_0_02)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtG_EFT_n_0.02_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtG_EFT_p_0.02_100K_time.root");
}

if(CtG_0_01)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtG_EFT_n_0.01_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_CtG_EFT_p_0.01_100K_time.root");
}
}
*/


/*

if(CtG)
{
if(CtG_0_04)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/counter_Events/CtG_EFT_n_0.4_sum_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/counter_Events/CtG_EFT_p_0.4_sum_100K_time.root");
}

if(CtG_0_03)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/counter_Events/CtG_EFT_n_0.3_sum_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/counter_Events/CtG_EFT_p_0.3_sum_100K_time.root");
}

if(CtG_0_02)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/counter_Events/CtG_EFT_n_0.2_sum_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/counter_Events/CtG_EFT_p_0.2_sum_100K_time.root");
}

if(CtG_0_01)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/counter_Events/CtG_EFT_n_0.1_sum_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/counter_Events/CtG_EFT_p_0.1_sum_100K_time.root");
}
}



if (CtB)
{
if(CtB_4_6)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_EFT_p_4.6_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_EFT_n_4.6_100K_time.root");
}

if(CtB_3_6)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_EFT_p_3.6_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_EFT_n_3.6_100K_time.root");
}

if(CtB_2_6)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_EFT_p_2.6_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_EFT_n_2.6_100K_time.root");
}

if(CtB_1_6)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_EFT_p_1.6_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_EFT_n_1.6_100K_time.root");
}

if(CtB_0_6)
{
TFile *EFT  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_EFT_p_0.6_100K_time.root");
TFile *EFT_p  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/RivetRoutines/samples100k/normalized_ttg_EFT_n_0.6_100K_time.root");
}
}

*/
//==================== photon pt ========================== 


//TH1F *h1 = (TH1F*)SM->Get ("h_ph_ptNominal_ll_reco_full_weighted_ttgamma_nominal");
//TH1F *h2 = (TH1F*)EFT->Get ("h_ph_ptNominal_ll_reco_full_weighted_ttgamma_nominal");
//TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_ptNominal_ll_reco_full_weighted_ttgamma_nominal");


/*
TH1F *h1 = (TH1F*)SM->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1F *h2 = (TH1F*)EFT->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
*/

/*
//TH1F *h1 = (TH1F*)SM->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1F *h1 = (TH1F*)SM->Get ("h_ph_ptNominal_ljet_truth_full_down");
TH1F *h2 = (TH1F*)EFT->Get ("h_ph_ptNominal_ljet_truth_full_down");
TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_ptNominal_ljet_truth_full_down");

*/







TH1F *h1 = (TH1F*)SM->Get ("photon_pT");
TH1F *h2 = (TH1F*)EFT->Get ("photon_pT");
TH1F *h3 = (TH1F*)EFT_p->Get ("photon_pT");

/*
TH1F *h1 = (TH1F*)SM->Get ("photon_eta");
TH1F *h2 = (TH1F*)EFT->Get ("photon_eta");
TH1F *h3 = (TH1F*)EFT_p->Get ("photon_eta");
*/



/*
TH1F *h1 = (TH1F*)SM->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1F *h2 = (TH1F*)EFT->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
*/

//========================== ph eta ==============

/*
TH1F *h1 = (TH1F*)SM->Get("h_ph_etaNominal_ljet_truth_full_down");
TH1F *h2 = (TH1F*)EFT->Get("h_ph_etaNominal_ljet_truth_full_down");
TH1F *h3 = (TH1F*)EFT_p->Get("h_ph_etaNominal_ljet_truth_full_down");
*/



/*
TH1F *h1 = (TH1F*)SM->Get("h_ph_etaNominal_ll_reco_full_weighted_down_ttgamma_nominal");
TH1F *h2 = (TH1F*)EFT->Get("h_ph_etaNominal_ll_reco_full_weighted_down_ttgamma_nominal");
TH1F *h3 = (TH1F*)EFT_p->Get("h_ph_etaNominal_ll_reco_full_weighted_down_ttgamma_nominal");
cout << "This is not true here " << endl;
*/



/*
  TH1F *h1 = (TH1F*)SM->Get ("h_ph_etaNominal_ll_reco_full_weighted_ttgamma_nominal");
  TH1F *h2 = (TH1F*)EFT->Get ("h_ph_etaNominal_ll_reco_full_weighted_ttgamma_nominal");
  TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_etaNominal_ll_reco_full_weighted_ttgamma_nominal");
  
*/

/*
  TH1F *h1 = (TH1F*)SM->Get ("h_ph_etaNominal_ljet_truth_full");
  TH1F *h2 = (TH1F*)EFT->Get ("h_ph_etaNominal_ljet_truth_full");
  TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_etaNominal_ljet_truth_full");
*/ 



 //=====================================
/*if(ph_eta)
{
TH1F *h1 = (TH1F*)SM->Get ("ATLAS_2017_I1604029/photon_eta");
TH1F *h2 = (TH1F*)EFT->Get ("ATLAS_2017_I1604029/photon_eta");
TH1F *h3 = (TH1F*)EFT_p->Get ("ATLAS_2017_I1604029/photon_eta");
}
*/

/*
if(jet_dR)
{
TH1F *h1 = (TH1F*)SM->Get ("h_ph_dRlyNominal_ll_reco_full_weighted_down_ttgamma_nominal");
TH1F *h2 = (TH1F*)EFT->Get ("h_ph_dRlyNominal_ll_reco_full_weighted_down_ttgamma_nominal");
TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_dRlyNominal_ll_reco_full_weighted_down_ttgamma_nominal");
}
*/

//================================= lep_photon dR =========================

/*
TH1F *h1 = (TH1F*)SM->Get ("h_ph_dRlyNominal_ll_reco_full_weighted_down_ttgamma_nominal");
TH1F *h2 = (TH1F*)EFT->Get ("h_ph_dRlyNominal_ll_reco_full_weighted_down_ttgamma_nominal");
TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_dRlyNominal_ll_reco_full_weighted_down_ttgamma_nominal");
*/


/*
TH1F *h1 = (TH1F*)SM->Get ("h_ph_dRlyNominal_ljet_truth_full");
TH1F *h2 = (TH1F*)EFT->Get ("h_ph_dRlyNominal_ljet_truth_full_down");
TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_dRlyNominal_ljet_truth_full_down");

*/




/*
 TH1F *h1 = (TH1F*)SM->Get ("h_ph_dRlyNominal_ll_reco_full_weighted_ttgamma_nominal");
 TH1F *h2 = (TH1F*)EFT->Get ("h_ph_dRlyNominal_ll_reco_full_weighted_ttgamma_nominal");
 TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_dRlyNominal_ll_reco_full_weighted_ttgamma_nominal");
 
*/


/*
   TH1F *h1 = (TH1F*)SM->Get ("h_ph_dRlyNominal_ljet_truth_full");
   TH1F *h2 = (TH1F*)EFT->Get ("h_ph_dRlyNominal_ljet_truth_full");
   TH1F *h3 = (TH1F*)EFT_p->Get ("h_ph_dRlyNominal_ljet_truth_full");
       
 */



//=================================================


if(bjet_dR)
{
TH1F *h1 = (TH1F*)SM->Get ("ATLAS_2017_I1604029/photon_bjet_dR_without_cut");
TH1F *h2 = (TH1F*)EFT->Get ("ATLAS_2017_I1604029/photon_bjet_dR_without_cut");
TH1F *h3 = (TH1F*)EFT_p->Get ("ATLAS_2017_I1604029/photon_bjet_dR_without_cut");
}

	cout << " integral "<< h1->Integral() << endl; 
/*
  h1 -> Scale(1/h1->Integral());
  h2 -> Scale(1/h2->Integral()) ;
  h3 -> Scale(1/h3->Integral());
*/

h1 -> Scale(1,"width");
h2 -> Scale (1,"width");
h3 -> Scale (1,"width") ;


//h1-> Scale(1/136);
//h2-> Scale(1/136);
//h3->Scale(1/136);
//  h1 -> Scale(1.359960048/239678);
//  h2 -> Scale (1.358895024/);
//  h3 -> Scale (1.395913222/);

 TH1F *hh = (TH1F*)h1->Clone();
 TH1F *hh_h3 = (TH1F*)h1->Clone();

  

  h1->SetLineColor(kRed);
  h2->SetLineColor(kBlue);
  h3->SetLineColor(kBlack);

  TPad *pad1 = new TPad("pad1", "pad1",0,0.3,1,1);
  pad1->Draw();
  pad1->cd();
  pad1->Range(-46.23116,-2425.435,353.7688,21828.91);
  pad1->SetFillColor(0);
  pad1->SetBorderMode(0);
  pad1->SetBorderSize(2);
  pad1->SetTickx(1);
  pad1->SetTicky(1);
  pad1->SetLeftMargin(0.1155779);
  pad1->SetRightMargin(0.1344221);
  pad1->SetFrameBorderMode(0);
  pad1->SetFrameBorderMode(0);


  pad1->Modified();  // newchange
  double ymax = h1->GetMaximum();
  cout<<"max y bin "<<ymax<<endl;
//  h1->GetYaxis()->SetRangeUser(0., ymax* 1.75);
if(ph_pt)
h1->GetYaxis()->SetRangeUser(0., 0.012);
if(ph_eta)
h1->GetYaxis()->SetRangeUser(0., 0.26 );


  //h1->GetYaxis()->SetRangeUser(0.102,0.22); 
  gStyle->SetOptStat(0);
  gStyle->SetStatY(0.9);
  gStyle->SetStatX(0.86);
  gStyle->SetOptTitle(0);
  h1->SetName("NO_RW");

  h2->SetName("RW");
  h1->Draw();

  gStyle->SetOptStat(0);
  gStyle->SetStatY(0.73);
  gStyle->SetStatX(0.86);
  gStyle->SetOptTitle(0);

  h3->Draw("SAMES");
  h2->Draw("SAMES");
 c1->Modified();

  h1->GetXaxis()->CenterTitle(true);
  h1->GetXaxis()->SetLabelFont(42);
  h1->GetXaxis()->SetLabelSize(0.03);
  h1->GetXaxis()->SetTitleSize(0.04);
  h1->GetXaxis()->SetTitleOffset(1.1);
  h1->GetXaxis()->SetTitleFont(42);
  h1->GetXaxis()->SetLabelOffset(0.007);


if(ph_pt)
{
//  h1->GetYaxis()->SetTitle("Events/GeV ");

h1->GetYaxis()->SetTitle("d#sigma/dp_{T} (#gamma)");
  h1->GetXaxis()->SetTitle("p_{T} (#gamma) [GeV]");
}
if(ph_eta)
{
h1->GetXaxis()->SetTitle("#eta(#gamma)");
h1->GetYaxis()->SetTitle("d#sigma/d#eta (#gamma)");

//h1->GetYaxis()->SetTitle("Events/unit of |#eta|");
}
if(lep_dR)
{
 h1->GetXaxis()->SetTitle("(#Delta R) (#gamma,lep)");
h1->GetYaxis()->SetTitle("Events/unit of #Delta R(#gamma,lep)");
}


/*
if(ph_pt)
{
	h1->GetYaxis()->SetTitle("Events");
//  h1->GetYaxis()->SetTitle("d#sigma/dp_{T} (#gamma)");
  h1->GetXaxis()->SetTitle("p_{T} (#gamma) [GeV]");
}
if(ph_eta)
{
h1->GetXaxis()->SetTitle("#eta(#gamma)");
h1->GetYaxis()->SetTitle("d#sigma/d#eta (#gamma)");
}
if(lep_dR)
{
 h1->GetXaxis()->SetTitle("(#Delta R) (#gamma,lep)");
 h1->GetYaxis()->SetTitle("d#sigma/d#Delta R(#gamma,lep)");
}


*/

if(jet_dR)
{
h1->GetXaxis()->SetTitle("#DeltaR(#gamma,jet)");
h1->GetYaxis()->SetTitle("d#sigma/d#DeltaR (#gamma,jet)");
}
if(bjet_dR)
{
h1->GetXaxis()->SetTitle("#DeltaR(#gamma,bjet)");
h1->GetYaxis()->SetTitle("d#sigma/d#DeltaR (#gamma,bjet)");
}


if(ph_pt)
{
  h2->GetYaxis()->SetTitle("d#sigma/dp_{T} (#gamma)");
  h2->GetXaxis()->SetTitle("p_{T} (#gamma) [GeV]");
}
if(ph_eta)
{
h2->GetXaxis()->SetTitle("#eta(#gamma)");
h2->GetYaxis()->SetTitle("d#sigma/d#eta (#gamma)");
}
if(lep_dR)
{
 h2->GetXaxis()->SetTitle("(#Delta R) (#gamma,lep)");
 h2->GetYaxis()->SetTitle("d#sigma/d#Delta R(#gamma,lep)");
}
if(jet_dR)
{
h2->GetXaxis()->SetTitle("#DeltaR(#gamma,jet)");
h2->GetYaxis()->SetTitle("d#sigma/d#DeltaR (#gamma,jet)");
}
if(bjet_dR)
{
h2->GetXaxis()->SetTitle("#DeltaR(#gamma,bjet)");
h2->GetYaxis()->SetTitle("d#sigma/d#DeltaR (#gamma,bjet)");
}



 h1->GetYaxis()->SetLabelFont(42);
 h1->GetYaxis()->SetLabelOffset(0.006);
 h1->GetYaxis()->SetLabelSize(0.03);
 h1->GetYaxis()->SetTitleSize(0.05);
 h1->GetYaxis()->SetTitleOffset(1.1);
 h1->GetYaxis()->SetTitleFont(42);
 h1->GetYaxis()->CenterTitle(true); 



//  TLegend *leg = new TLegend(0.145363,0.66962,0.295739,0.874492,NULL,"brNDC");

//if (ph_eta)
//TLegend *leg = new TLegend(0.533835,0.208195,0.684211,0.411222,NULL,"brNDC"); // if ph_eta
//else
//{
//  TLegend *leg = new TLegend(0.637845,0.641934,0.788221,0.844961,NULL,"brNDC");
//}

//TLegend *leg = new TLegend(0.547619,0.655744,0.697995,0.858247,NULL,"brNDC");
TLegend *leg = new TLegend(0.35589,0.665928,0.506266,0.868955,NULL,"brNDC");



 leg->SetFillColor(0);
 leg->SetBorderSize(0);
 leg->SetTextFont(42);
 leg->SetTextSize(0.035);
 leg->SetLineColor(1);
 leg->SetLineStyle(1);
 leg->SetLineWidth(1);


 leg->AddEntry(h1,"SM_NLO_prod","F");//"lpe");


//=============================
if( CtW_1_8)
{

 leg->AddEntry(h2,"CtW_n_1.8","F");
 leg->AddEntry(h3,"CtW_p_1.8","F");
 leg->AddEntry(hh,"SM - CtW_n_1.8","F");
 leg->AddEntry(hh_h3,"SM - CtW_p_1.8", "F");
}

if(CtW_1_6)

{

 leg->AddEntry(h2,"CtW_n_1.6","F");
 leg->AddEntry(h3,"CtW_p_1.6","F");
 leg->AddEntry(hh,"SM - CtW_n_1.6","F");
 leg->AddEntry(hh_h3,"SM - CtW_p_1.6", "F");
}

if(CtW_1_4)
{
 leg->AddEntry(h2,"CtW_n_1.4","F");
 leg->AddEntry(h3,"CtW_p_1.4","F");
 leg->AddEntry(hh,"SM - CtW_n_1.4","F");
 leg->AddEntry(hh_h3,"SM - CtW_p_1.4", "F");
}


if (CtW_1_2)
{
 leg->AddEntry(h2,"CtW_n_1.2","F");
 leg->AddEntry(h3,"CtW_p_1.2","F");
 leg->AddEntry(hh,"SM - CtW_n_1.2","F");
 leg->AddEntry(hh_h3,"SM - CtW_p_1.2", "F");
}

if (CtW_1_0)
{
 leg->AddEntry(h2,"CtW_n_1.0","F");
 leg->AddEntry(h3,"CtW_p_1.0","F");
 leg->AddEntry(hh,"SM - CtW_n_1.0","F");
 leg->AddEntry(hh_h3,"SM - CtW_p_1.0", "F");
}
//======================================

/*
if(CtG_0_04)
{
 leg->AddEntry(h2,"CtG_n_0_04","F");
 leg->AddEntry(h3,"CtG_p_0_04","F");
 leg->AddEntry(hh,"SM - CtG_n_0_04","F");
 leg->AddEntry(hh_h3,"SM - CtG_p_0_04", "F");
}
if(CtG_0_03)
{
 leg->AddEntry(h2,"CtG_n_0_03","F");
 leg->AddEntry(h3,"CtG_p_0_03","F");
 leg->AddEntry(hh,"SM - CtG_n_0_03","F");
 leg->AddEntry(hh_h3,"SM - CtG_p_0_03", "F");
}

if(CtG_0_02)
{
 leg->AddEntry(h2,"CtG_n_0_02","F");
 leg->AddEntry(h3,"CtG_p_0_02","F");
 leg->AddEntry(hh,"SM - CtG_n_0_02","F");
 leg->AddEntry(hh_h3,"SM - CtG_p_0_02", "F");
}

if(CtG_0_01)
{
 leg->AddEntry(h2,"CtG_n_0_01","F");
 leg->AddEntry(h3,"CtG_p_0_01","F");
 leg->AddEntry(hh,"SM - CtG_n_0_01","F");
 leg->AddEntry(hh_h3,"SM - CtG_p_0_01", "F");
}
*/



if(CtG_0_04)
{
 leg->AddEntry(h2,"CtG_n_0_4","F");
 leg->AddEntry(h3,"CtG_p_0_4","F");
 leg->AddEntry(hh,"SM - CtG_n_0_4","F");
 leg->AddEntry(hh_h3,"SM - CtG_p_0_4", "F");
}
if(CtG_0_03)
{
 leg->AddEntry(h2,"CtG_n_0_3","F");
 leg->AddEntry(h3,"CtG_p_0_3","F");
 leg->AddEntry(hh,"SM - CtG_n_0_3","F");
 leg->AddEntry(hh_h3,"SM - CtG_p_0_3", "F");
}

if(CtG_0_02)
{
 leg->AddEntry(h2,"CtG_n_0_2","F");
 leg->AddEntry(h3,"CtG_p_0_2","F");
 leg->AddEntry(hh,"SM - CtG_n_0_2","F");
 leg->AddEntry(hh_h3,"SM - CtG_p_0_2", "F");
}

if(CtG_0_01)
{
 leg->AddEntry(h2,"CtG_n_0_1","F");
 leg->AddEntry(h3,"CtG_p_0_1","F");
 leg->AddEntry(hh,"SM - CtG_n_0_1","F");
 leg->AddEntry(hh_h3,"SM - CtG_p_0_1", "F");
}

//=============================


if(CtB_4_6)
{
 leg->AddEntry(h2,"SM_EFT","F");
 leg->AddEntry(hh,"(SM_NLO_prod - SM_EFT)/SM_NLO_prod","F");

// leg->AddEntry(h2,"SM_EFT","F");
// leg->AddEntry(hh,"SM_EFT_WZ - SM_EFT","F");


}
if(CtB_3_6)
{
 leg->AddEntry(h2,"CtB_n_3_6","F");
 leg->AddEntry(h3,"CtB_p_3_6","F");
 leg->AddEntry(hh,"SM - CtB_n_3_6","F");
 leg->AddEntry(hh_h3,"SM - CtB_p_3_6", "F");
}
if(CtB_2_6)
{
 leg->AddEntry(h2,"CtB_n_2_6","F");
 leg->AddEntry(h3,"CtB_p_2_6","F");
 leg->AddEntry(hh,"SM - CtB_n_2_6","F");
 leg->AddEntry(hh_h3,"SM - CtB_p_2_6", "F");
}
if(CtB_1_6)
{
 leg->AddEntry(h2,"CtB_n_1_6","F");
 leg->AddEntry(h3,"CtB_p_1_6","F");
 leg->AddEntry(hh,"SM - CtB_n_1_6","F");
 leg->AddEntry(hh_h3,"SM - CtB_p_1_6", "F");
}
if(CtB_0_6)
{
 leg->AddEntry(h2,"CtB_n_0_6","F");
 leg->AddEntry(h3,"CtB_p_0_6","F");
 leg->AddEntry(hh,"SM - CtB_n_0_6","F");
 leg->AddEntry(hh_h3,"SM - CtB_p_0_6", "F");
}


//============================

//========================================
 leg->Draw();
 c1->cd();



TPad  *pad2 = new TPad("pad2", "pad2",0,0,1,0.3);
 pad2->Draw();
 pad2->cd();

 pad2->Range(-46.73368,-1.406446,353.2663,0.5209673);
 pad2->SetFillColor(0);
 pad2->SetBorderMode(0);
 pad2->SetBorderSize(0);
 pad2->SetGridy();
 pad2->SetTickx(1);
 pad2->SetTicky(1);
 pad2->SetLeftMargin(0.1168342);
 pad2->SetRightMargin(0.1331658);
 pad2->SetTopMargin(0.0328152);
 pad2->SetBottomMargin(0.492228);
 pad2->SetFrameBorderMode(0);
 pad2->SetFrameBorderMode(0);

// TH1F *hh = (TH1F*)h1->Clone();
hh->SetFillColor(kGreen);
hh_h3->SetFillColor(kOrange+8);
hh_h3->SetFillStyle(3144);
// TH1F *hh_h3 = (TH1F*)h1->Clone();
 hh_h3->SetLineColor(kRed);

 hh->Sumw2();
 hh_h3->Sumw2();
 for (int ibin=1;ibin<=hh->GetNbinsX();ibin++)
   {
     Float_t ndata  = h1->GetBinContent(ibin);
     Float_t ndata_err  = h1->GetBinError(ibin);
     Float_t nmc    = h2->GetBinContent(ibin);
     Float_t nmc_err  = h2->GetBinError(ibin);
if (ndata !=0 )
{
     Float_t bin  = (ndata-nmc)/ndata;

     Float_t num_error_p1 = sqrt((ndata_err*ndata_err)+(nmc_err*nmc_err)) ;
     Float_t den_error_p1 = ndata - nmc ;
     Float_t error =  bin * sqrt((( ndata_err/ndata )*( ndata_err/ndata)) + (( num_error_p1/den_error_p1)* (num_error_p1/den_error_p1 )));    


     hh->SetBinContent(ibin,bin);
     hh->SetBinError(ibin,error); }
   }
 

 for (int ibin=1;ibin<=hh_h3->GetNbinsX();ibin++)
   {
     Float_t ndata  = h1->GetBinContent(ibin);
     Float_t nmc    = h3->GetBinContent(ibin);
if(ndata!=0  )
{
     Float_t bin  = (ndata-nmc)/ndata;
     hh_h3->SetBinContent(ibin,bin);

     Float_t ndata_err  = h1->GetBinError(ibin);
     Float_t nmc_err  = h3->GetBinError(ibin);

	cout <<  " bin number  " <<  ibin  <<  "hh_h3 bin content =   " << bin  << endl;
//     Float_t error = sqrt((ndata_err*ndata_err)+(nmc_err*nmc_err)) ;
//     Float_t error = bin * sqrt((( ndata_err/ndata )*( ndata_err/ndata)) + ((nmc_err/nmc)* (nmc_err/nmc )));

     Float_t num_error_p1 = sqrt((ndata_err*ndata_err)+(nmc_err*nmc_err)) ;
     Float_t den_error_p1 = ndata - nmc ;
     Float_t error =  bin * sqrt((( ndata_err/ndata )*( ndata_err/ndata)) + (( num_error_p1/den_error_p1)* (num_error_p1/den_error_p1 )));

     hh_h3->SetBinError(ibin,error);
     cout << "hh_h3 ibin =   " << error  << endl; 

}
   }

// hh->Sumw2();
// hh_h3->Sumw2();
// hh->Draw("E2");
// hh_h3->Draw("E2 ");

// hh -> Draw("E2 same");

double ymin_h3 = hh_h3->GetMinimum();
double ymin_hh=  hh -> GetMinimum();
double ymax_hh = hh -> GetMaximum();


//hh_h3-> Scale(1,"width");
//hh ->Scale (1, "width");

cout << "ymax_hh  = " << ymax_hh  <<  "ymin_h3  = " << ymin_h3   <<  " ymin_hh  " << ymin_hh << endl; 
//if (ymin_h3 <  ymin_hh) 
//hh_h3->GetYaxis()->SetRangeUser(ymax_hh*(0.4), ymax_hh*(-0.1));
//hh_h3->GetYaxis()->SetRangeUser(ymin_h3*1.12, ymax_hh*(-4));

if (ph_pt)
hh_h3->GetYaxis()->SetRangeUser(ymin_hh*1.5, ymax_hh*(-1.12));
if(ph_eta)
hh->GetYaxis()->SetRangeUser(ymin_hh*1.5, ymax_hh*(2));



// hh_h3->Draw("E2 ");

 hh -> Draw("E2");
  
  hh->GetXaxis()->CenterTitle(true);
  hh->GetXaxis()->SetLabelFont(42);
  hh->GetXaxis()->SetLabelSize(0.076);
  hh->GetXaxis()->SetTitleSize(0.1);
  hh->GetXaxis()->SetTitleOffset(0.9);
  hh->GetXaxis()->SetTitleFont(42);
  hh->GetXaxis()->SetLabelOffset(0.007);


if(ph_pt)
{
  hh->GetXaxis()->SetTitle("p_{T} (#gamma) [GeV]");
}
if(ph_eta)
{
hh->GetXaxis()->SetTitle("#eta(#gamma)");
}
if(lep_dR)
{
 hh->GetXaxis()->SetTitle("(#Delta R) (#gamma,lep)");
}



if(jet_dR)
{
hh->GetXaxis()->SetTitle("#DeltaR(#gamma,jet)");
}
if(bjet_dR)
{
hh->GetXaxis()->SetTitle("#DeltaR(#gamma,bjet)");
}




  hh->GetXaxis()->SetTitleFont(42);


 hh->GetYaxis()->SetTitle("(SM-EFT)/SM");
 hh->GetYaxis()->CenterTitle(true);
// hh->GetYaxis()->SetNdivisions(2000);
 hh->GetYaxis()->SetLabelSize(0.076);
 hh->GetYaxis()->SetTitleSize(0.076);
 hh->GetYaxis()->SetLabelFont(42);
 hh->GetYaxis()->SetTitleFont(42);
 hh->GetYaxis()->SetTitleOffset(0.7);
 hh->GetYaxis()->SetLabelOffset(0.007) ;


 hh->SetStats(1);
 hh->SetMarkerStyle(20);
 hh->SetMarkerSize(0.9);
 hh->SetLineColor(1);

 hh_h3->SetMarkerStyle(20);
  hh_h3->SetMarkerSize(0.9);
  hh_h3->SetMarkerColor(kRed);


//gPad->RedrawAxis();

//c1->cd(); // by me now 
 pad2->Modified();
 c1->cd();
 c1->Modified();
 c1->cd();
 c1->SetSelected(c1);
 c1->ToggleToolBar();

if(ph_pt)
{
if (CtW_1_8)
{
c1->SaveAs("ratio_ph_pt_CtW_1_8_reco.pdf");
//c1->SaveAs("ratio_ph_pt_CtW_1_8_particle.pdf");
}
if (CtW_1_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtW_1_6.pdf");}
if (CtW_1_4)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtW_1_4.pdf");}
if (CtW_1_2)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtW_1_2.pdf");}
if (CtW_1_0)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtW_1_0.pdf");}

/*
if (CtG_0_04)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtG_0_04.pdf");}
if (CtG_0_03)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtG_0_03.pdf");}
if (CtG_0_02)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtG_0_02.pdf");}
if (CtG_0_01)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtG_0_01.pdf");}
*/

if (CtG_0_04)
{
c1->SaveAs("ratio_ph_pt_CtG_0_04_particle.pdf");
//c1->SaveAs("ratio_ph_pt_CtG_0_04_reco.pdf");
}
if (CtG_0_03)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_pt_CtG_0_03.pdf");}
if (CtG_0_02)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_pt_CtG_0_02.pdf");}
if (CtG_0_01)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_pt_CtG_0_01.pdf");}


if (CtB_4_6)
{
c1->SaveAs("ratio_ph_pt_NLO_EFT_SM_reco.pdf");
//c1->SaveAs("ratio_ph_pt_NLO_EFT_SM_particle.pdf");
//c1->SaveAs("ratio_ph_pt_CtB_4_6_reco.pdf");
//c1->SaveAs("ratio_ph_pt_CtB_4_6_particle.pdf");
}
if (CtB_3_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtB_3_6.pdf");}
if (CtB_2_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtB_2_6.pdf");}
if (CtB_1_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtB_1_6.pdf");}
if (CtB_0_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_pt_CtB_0_6.pdf");}
}

//===========================================

if(ph_eta)
{
if (CtW_1_8)
{
//c1->SaveAs("ratio_ph_eta_CtW_1_8_reco.pdf");
//c1->SaveAs("ratio_ph_eta_CtW_1_8_particle.pdf");
}
if (CtW_1_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtW_1_6.pdf");}
if (CtW_1_4)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtW_1_4.pdf");}
if (CtW_1_2)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtW_1_2.pdf");}
if (CtW_1_0)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtW_1_0.pdf");}

/*
if (CtG_0_04)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtG_0_04.pdf");}
if (CtG_0_03)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtG_0_03.pdf");}
if (CtG_0_02)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtG_0_02.pdf");}
if (CtG_0_01)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtG_0_01.pdf");}

*/

if (CtG_0_04)
{
//c1->SaveAs("ratio_ph_eta_CtG_0_04_particle.pdf");
c1->SaveAs("ratio_ph_eta_CtG_0_04_reco.pdf");
}
if (CtG_0_03)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_eta_CtG_0_03.pdf");}
if (CtG_0_02)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_eta_CtG_0_02.pdf");}
if (CtG_0_01)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_eta_CtG_0_01.pdf");}



if (CtB_4_6)
{
c1->SaveAs("ratio_ph_eta_NLO_EFT_SM_reco.pdf");
//c1->SaveAs("ratio_ph_eta_NLO_EFT_SM_particle.pdf");
}
if (CtB_3_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtB_3_6.pdf");}
if (CtB_2_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtB_2_6.pdf");}
if (CtB_1_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtB_1_6.pdf");}
if (CtB_0_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_eta_CtB_0_6.pdf");}

}



if(jet_dR)
{
if (CtW_1_8)
{c1->SaveAs("ratio_ph_jet_dR_CtW_1_8.pdf");}
if (CtW_1_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtW_1_6.pdf");}
if (CtW_1_4)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtW_1_4.pdf");}
if (CtW_1_2)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtW_1_2.pdf");}
if (CtW_1_0)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtW_1_0.pdf");}


if (CtG_0_04)
{
//c1->SaveAs("ratio_ph_jet_dR_CtG_0_04_particle.pdf");
c1->SaveAs("ratio_ph_jet_dR_CtG_0_04_reco.pdf");
}
if (CtG_0_03)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_jet_dR_CtG_0_03.pdf");}
if (CtG_0_02)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_jet_dR_CtG_0_02.pdf");}
if (CtG_0_01)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_jet_dR_CtG_0_01.pdf");}

/*
if (CtG_0_04)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtG_0_04.pdf");}
if (CtG_0_03)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtG_0_03.pdf");}
if (CtG_0_02)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtG_0_02.pdf");}
if (CtG_0_01)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtG_0_01.pdf");}
*/

if (CtB_4_6)
{
c1->SaveAs("ratio_ph_jet_dR_CtB_4_6_reco.pdf");
//c1->SaveAs("ratio_ph_jet_dR_CtB_4_6_particle.pdf");
}
if (CtB_3_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtB_3_6.pdf");}
if (CtB_2_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtB_2_6.pdf");}
if (CtB_1_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtB_1_6.pdf");}
if (CtB_0_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_jet_dR_CtB_0_6.pdf");}
}

if(lep_dR)
{
if (CtW_1_8)
{
c1->SaveAs("ratio_ph_lep_dR_CtW_1_8_reco.pdf");
//c1->SaveAs("ratio_ph_lep_dR_CtW_1_8_particle.pdf");

}
if (CtW_0_9)
{c1->SaveAs("../hist_plot/ratio_ph_lep_dR_CtW_1_6.pdf");}
if (CtW_1_4)
{c1->SaveAs("../hist_plot/ratio_ph_lep_dR_CtW_1_4.pdf");}
if (CtW_1_2)
{c1->SaveAs("../hist_plot/ratio_ph_lep_dR_CtW_1_2.pdf");}
if (CtW_1_0)
{c1->SaveAs("../hist_plot/ratio_ph_lep_dR_CtW_1_0.pdf");}


if (CtG_0_04)
{
c1->SaveAs("ratio_ph_lep_dR_CtG_0_04_particle.pdf");
//c1->SaveAs("ratio_ph_lep_dR_CtG_0_04_reco.pdf");
}
if (CtG_0_03)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_lep_dR_CtG_0_03.pdf");}
if (CtG_0_02)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_lep_dR_CtG_0_02.pdf");}
if (CtG_0_01)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_lep_dR_CtG_0_01.pdf");}


/*
if (CtG_0_04)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_lep_dR_CtG_0_04.pdf");}
if (CtG_0_03)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_lep_dR_CtG_0_03.pdf");}
if (CtG_0_02)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_lep_dR_CtG_0_02.pdf");}
if (CtG_0_01)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_lep_dR_CtG_0_01.pdf");}
*/
if (CtB_4_6)
{
//c1->SaveAs("ratio_ph_lep_dR_NLO_EFT_SM_reco.pdf");
c1->SaveAs("ratio_ph_lep_dR_NLO_EFT_SM_particle.pdf");
}
if (CtB_3_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_lep_dR_CtB_3_6.pdf");}
if (CtB_2_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_lep_dR_CtB_2_6.pdf");}
if (CtB_1_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_lep_dR_CtB_1_6.pdf");}
if (CtB_0_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_lep_dR_CtB_0_6.pdf");}

}

if(bjet_dR)
{
if (CtW_1_8)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_bjet_dR_CtW_1_8.pdf");}
if (CtW_1_6)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_bjet_dR_CtW_1_6.pdf");}
if (CtW_1_4)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_bjet_dR_CtW_1_4.pdf");}
if (CtW_1_2)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_bjet_dR_CtW_1_2.pdf");}
if (CtW_1_0)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_bjet_dR_CtW_1_0.pdf");}

if (CtG_0_04)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_bjet_dR_CtG_0_04.pdf");}
if (CtG_0_03)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_bjet_dR_CtG_0_03.pdf");}
if (CtG_0_02)
{c1->SaveAs("../new_der/run/stat_50k_EFT_plots/ratio_ph_bjet_dR_CtG_0_02.pdf");}
if (CtG_0_01)
{c1->SaveAs("../hist_plot/ratio_ph_bjet_dR_CtG_0_01.pdf");}


/*
if (CtG_0_04)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_bjet_dR_CtG_0_04.pdf");}
if (CtG_0_03)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_bjet_dR_CtG_0_03.pdf");}
if (CtG_0_02)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_bjet_dR_CtG_0_02.pdf");}
if (CtG_0_01)
{c1->SaveAs("../new_der/run/bigStat_test_EFT_plots/ratio_ph_bjet_dR_CtG_0_01.pdf");}

*/



if (CtB_4_6)
{c1->SaveAs("../hist_plot/ratio_ph_bjet_dR_CtB_4_6.pdf");}
if (CtB_3_6)
{c1->SaveAs("../hist_plot/ratio_ph_bjet_dR_CtB_3_6.pdf");}
if (CtB_2_6)
{c1->SaveAs("../hist_plot/ratio_ph_bjet_dR_CtB_2_6.pdf");}
if (CtB_1_6)
{c1->SaveAs("../hist_plot/ratio_ph_bjet_dR_CtB_1_6.pdf");}
if (CtB_0_6)
{c1->SaveAs("../hist_plot/ratio_ph_bjet_dR_CtB_0_6.pdf");}
}


//=================================================
 }

