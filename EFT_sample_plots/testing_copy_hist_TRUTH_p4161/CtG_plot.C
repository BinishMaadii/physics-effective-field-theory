TCanvas *c1 = new TCanvas("c1","Shower_Shape_Variables",800,800);
#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <math.h>
#include <TH1D.h>
#include <THStack.h>
//  void plot(TString obs,TString title,TString dir){
    void CtG_plot()
{

	
  gROOT->SetStyle("Plain");       // Switches off the ROOT default style
  gPad->UseCurrentStyle();        // this makes everything black and white,
//  c1->SetLogy(1);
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

  
  //  c1->SetLogy(1);


    TFile *EFT = nullptr;
    TFile *EFT_p = nullptr;
    TH1D *h1 = nullptr;
    TH1D *h2 = nullptr;
    TH1D *h3 = nullptr;

int CtG_0_04 = 1;
int CtG = 1;
int ph_pt = 1;

TFile *SM  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412194_CtB_0_CtG_0_CtW_0/PL1_412194_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");
//============================
if(CtG_0_04 == 1){
EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412202_CtB_0_CtG_n1_CtW_0/PL1_412202_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");
EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412216_CtB_0_CtG_p1_CtW_0/PL1_412216_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");
}
if (ph_pt == 1){
h1 = (TH1D*)SM->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
h2 = (TH1D*)EFT->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
h3 = (TH1D*)EFT_p->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
}
//========================== ph eta ==============

h1->Draw("hist");
}

/*

cout << " integral "<< h1->Integral() << endl;

h1 -> Scale(1,"width");
h2 -> Scale (1,"width");
h3 -> Scale (1,"width") ;

TH1D *hh = (TH1D*)h1->Clone();
TH1D *hh_h3 = (TH1D*)h1->Clone();

// hh->GetYaxis()->SetNdivisions(2);
// TH1D *hh = new TRatioPlot(h1);
// TH1D *hh_h3 = new TRatioPlot(h1);
//hh -> Scale(1,"width");
//hh_h3 -> Scale(1,"width");  

  h1->SetLineColor(kRed);
  h2->SetLineColor(kBlue);
  h3->SetLineColor(kBlack);

  h1->SetLineWidth(2);
  h2->SetLineWidth(2);
  h3->SetLineWidth(2);


  TPad *pad1 = new TPad("pad1", "pad1",0,0.3,1,1);
  pad1->Draw();
  pad1->cd();
//  pad1->SetLogy();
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
  //pad1->SetLogy(1);

  pad1->Modified();  // newchange
  double ymax = h1->GetMaximum();
  cout<<"max y bin "<<ymax<<endl;
if (ph_eta)
h1->GetYaxis()->SetRangeUser(0, ymax* 1.25);
if (ph_pt)
{ h1->GetYaxis()->SetRangeUser(-0.0003., ymax* 1.19);
//h1->GetYaxis()->SetRangeUser(0., ymax* 1.2); // it was  for fine binning
h1->GetXaxis()->SetRangeUser(0,500);
}

  gStyle->SetOptStat(0);
  gStyle->SetStatY(0.9);
  gStyle->SetStatX(0.86);
  gStyle->SetOptTitle(0);
  h1->SetName("NO_RW");
  //pad1->SetLogy(1);
  h2->SetName("RW");

h1-> Draw();
//else
//{h1 -> Draw ();}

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
 h1->GetYaxis()->SetTitle("d#sigma/dp_{T} (#gamma) [fb/GeV]");
//  h1->GetYaxis()->SetTitle("Events/GeV ");
          h1->GetXaxis()->SetTitle("p_{T} (#gamma) [GeV]");
}
if(ph_eta)
{
h1->GetXaxis()->SetTitle("#eta(#gamma)");
h1->GetYaxis()->SetTitle("d#sigma/d#eta (#gamma) [fb]");
//h1->GetYaxis()->SetTitle("Events/unit of |#eta|");
}



if(ph_pt)
{
  h2->GetYaxis()->SetTitle("d#sigma/dp_{T} (#gamma) [fb/GeV]");
  h2->GetXaxis()->SetTitle("p_{T} (#gamma) [GeV]");
}
if(ph_eta)
{
h2->GetXaxis()->SetTitle("#eta(#gamma) [fb]");
h2->GetYaxis()->SetTitle("d#sigma/d#eta (#gamma)");
}



 h1->GetYaxis()->SetLabelFont(42);
 h1->GetYaxis()->SetLabelOffset(0.006);
 h1->GetYaxis()->SetLabelSize(0.03);
 h1->GetYaxis()->SetTitleSize(0.05);
 h1->GetYaxis()->SetTitleOffset(1.1);
 h1->GetYaxis()->SetTitleFont(42);
 h1->GetYaxis()->CenterTitle(true);


Double_t t5=0.16, t6=0.912892;
float tsize=0.04; float tsize1=0.045;
TLatex *   tex3 = new TLatex(t5,t6,"ATLAS  Simulation work in progress     #sqrt[]{s} = 13 TeV");
tex3->SetNDC(); tex3->SetTextFont(42); tex3->SetTextSize(tsize1); tex3->SetLineWidth(2);  tex3->Draw();

//  TLegend *leg = new TLegend(0.145363,0.66962,0.295739,0.874492,NULL,"brNDC");

//if (ph_eta)
//TLegend *leg = new TLegend(0.533835,0.208195,0.684211,0.411222,NULL,"brNDC"); // if ph_eta
//else
//{
//  TLegend *leg = new TLegend(0.637845,0.641934,0.788221,0.844961,NULL,"brNDC"); // before adding denominator
//}

TLegend *leg = new TLegend(0.573935,0.645626,0.724311,0.848653,NULL,"brNDC");


 leg->SetFillColor(0);
 leg->SetBorderSize(0);
 leg->SetTextFont(42);
 leg->SetTextSize(0.035);
 leg->SetLineColor(1);
 leg->SetLineStyle(1);
 leg->SetLineWidth(1);


 leg->AddEntry(h1,"SM","F");//"lpe");





if(CtG_0_04)
{
 leg->AddEntry(h2,"CtG_n_0_4","F");
 leg->AddEntry(h3,"CtG_p_0_4","F");
 leg->AddEntry(hh,"(SM - CtG_n_0_4)/SM","F");
 leg->AddEntry(hh_h3,"(SM - CtG_p_0_4)/SM", "F");
}

if(CtG_0_02)
{
 leg->AddEntry(h2,"CtG_n_0_2","F");
 leg->AddEntry(h3,"CtG_p_0_2","F");
 leg->AddEntry(hh,"(SM - CtG_n_0_2)/SM","F");
 leg->AddEntry(hh_h3,"(SM - CtG_p_0_2)/SM", "F");
}

*/

//}
