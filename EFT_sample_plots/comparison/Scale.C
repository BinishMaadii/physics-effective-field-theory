TCanvas *c1 = new TCanvas("c1","Shower_Shape_Variables",800,800);

#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <math.h>
#include <TH1D.h>
#include <THStack.h>


    void Scale()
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

TFile *SM  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/Results_Step5_Stress_v11_100_300John_N_ph_pt.root");
TH1F *h1 = (TH1F*)SM->Get ("truth_distribution");
h1 -> Sumw2() ;
// h1 -> Scale (1,"width");

h1 -> Draw("text");

}
