TCanvas *c1 = new TCanvas("c1","Shower_Shape_Variables",1500,900);

#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <math.h>
#include <TH1D.h>
#include <THStack.h>
    void Scale_ph_dRly()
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
  c1->SetLeftMargin(0.100801);
  c1->SetRightMargin(0.0754339);
  c1 ->SetBottomMargin(0.189498);
  c1 ->SetTopMargin(0.0993151);
  c1->SetFrameBorderMode(0);
  c1->SetFrameBorderMode(0);
gStyle->SetOptStat(0);
TFile *toy  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/JULY_TREX_fitter/TRExFitter/ver11_ttgamma_toy_ph_dRly_20_07_21/Toys/Toys.root"); // ver11_ttgamma_toy_ph_dRly_19_07_21 
TH1F *mean = (TH1F*)toy->Get ("pull_mean");
TH1F *sigma = (TH1F*)toy->Get ("pull_sigma");
mean -> Sumw2() ;
sigma -> Sumw2();
mean ->GetYaxis()->CenterTitle(true);
mean -> GetYaxis()-> SetTitleOffset(1.1);

mean -> SetMarkerColor(kBlue) ;
mean ->SetMarkerStyle(105);
mean ->SetMarkerSize(1);
sigma -> SetMarkerColor(kRed) ;
sigma ->SetMarkerStyle(105);
sigma ->SetMarkerSize(1);
mean -> Draw();
sigma -> Draw ("same");
TLegend *leg = new TLegend(0.176235,0.630155,0.326435,0.833763,NULL,"brNDC"); // if ph_eta
 leg->SetFillColor(0);
 leg->SetBorderSize(0);
 leg->SetTextFont(42);
 leg->SetTextSize(0.035);
 leg->SetLineColor(1);
 leg->SetLineStyle(1);
 leg->SetLineWidth(1);
 leg->AddEntry(mean,"mean","p");//"lpe");
 leg->AddEntry(sigma,"sigma","p");
 leg -> Draw ();


        TLatex *   tex = new TLatex(0.5,0.5,"");
        tex = new TLatex(0.678905,0.83634,"#sqrt{s} = 13 TeV, 139 fb^{-1}");
        tex->SetNDC();
        tex->SetTextFont(73);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
        tex = new TLatex(0.385,0.786082,"single lepton channel");
        tex->SetNDC();
        tex->SetTextFont(43);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
        tex = new TLatex(0.385,0.83634,"#bf{#it{ATLAS}} Simulation Internal");
        tex->SetNDC();
        tex->SetTextFont(43);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
        tex = new TLatex(0.662884,0.739726,"#DeltaR(#gamma,l)"); // /eta(#gamma)
        tex->SetNDC();
        tex->SetTextFont(43);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();

TLine *l = new TLine(0,1,9,1); //(x-axis start value, y-value start , x-axis end value, y-value end should be equal to start )
l->SetLineColor(kRed);
l->SetLineWidth(2);
l->SetLineStyle(2);
l -> Draw ();

TLine *l2 = new TLine(0,0,9,0); //(x-axis start value, 0, x-axis end value, 0 )
l2->SetLineColor(kBlue);
l2->SetLineWidth(2);
l2->SetLineStyle(2);
l2 -> Draw ();

c1-> SaveAs("Toy_test_ph_dRly_20_07_21.pdf");

c1-> SaveAs("Toy_test_ph_dRly_20_07_21.png");
}

