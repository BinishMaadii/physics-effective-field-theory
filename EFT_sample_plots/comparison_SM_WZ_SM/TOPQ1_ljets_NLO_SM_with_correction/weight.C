TCanvas *c1 = new TCanvas("c1","Shower_Shape_Variables",1200,1200);

#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <math.h>
#include <TH1D.h>
#include <THStack.h>


    void weight()
{
  gROOT->SetStyle("Plain");       // Switches off the ROOT default style
  gPad->UseCurrentStyle();        // this makes everything black and white,
  gROOT->ForceStyle();            // forces the style chosen above to be used,
  gStyle->SetOptStat(0);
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

TFile *SM  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/nominal/unfoldinputs/EFT_SM/PL1_SMEFT_cuts_check_MC16aed_ttgamma_nominal.root");
//TFile *SM  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/nominal/unfoldinputs/NLO_prod/PL1_NLO_prod_cuts_check_MC16aed_ttgamma_nominal.root");


TH1D *hvar = new TH1D("part_weight", "", 12, 0.0, 12);


//TH1F *h1 = (TH1F*)SM->Get ("reco_weight_pt") ;
TH1F *h1 = (TH1F*)SM->Get ("part_weight_pt");
 for (int ibin=1;ibin<=h1->GetNbinsX();ibin++)
   {
    hvar -> SetBinContent(ibin, h1->GetBinContent(ibin));
 }


hvar ->GetXaxis()->SetBinLabel(1,"25") ;
hvar ->GetXaxis()->SetBinLabel(2,"30") ;
hvar ->GetXaxis()->SetBinLabel(3,"35") ;
hvar ->GetXaxis()->SetBinLabel(4,"40") ;
hvar ->GetXaxis()->SetBinLabel(5,"47") ;
hvar ->GetXaxis()->SetBinLabel(6,"55") ;
hvar ->GetXaxis()->SetBinLabel(7,"70") ;
hvar ->GetXaxis()->SetBinLabel(8,"85") ;
hvar ->GetXaxis()->SetBinLabel(9,"132") ;
hvar ->GetXaxis()->SetBinLabel(10,"180") ;
hvar ->GetXaxis()->SetBinLabel(11,"300") ;
hvar ->GetXaxis()->SetBinLabel(12,"500") ;

//hvar ->GetYaxis()->SetRangeUser(-0.06,0.08);

hvar ->GetYaxis()->SetRangeUser(-0.3,0.4);
//hvar ->GetXaxis()->SetTitle("reco_weight_pt");
hvar ->GetXaxis()->SetTitle("part_weight_pt");
hvar -> Draw ("text");

c1 -> SaveAs("SMEFT_part_pt_weight.pdf");
// -> SaveAs("SMEFT_reco_pt_weight.pdf");


//c1 -> SaveAs("NLO_prod_part_pt_weight.pdf");
//c1 -> SaveAs("NLO_prod_reco_pt_weight.pdf");

}
