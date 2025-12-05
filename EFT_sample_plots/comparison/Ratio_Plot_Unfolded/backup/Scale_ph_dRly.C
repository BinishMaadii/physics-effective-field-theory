TCanvas *c1 = new TCanvas("c1","Shower_Shape_Variables",1500,800);

#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <math.h>
#include <TH1D.h>
#include <THStack.h>

TH1D * definevar1dHistogram(TString hname, int xbinnum_5, double xbins_5[], TString xtitle, int color);
void addOverflow(TH1D *h);
void addUnderflow(TH1D *h);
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
  c1->SetLeftMargin(0.12);
  c1->SetRightMargin(0.12);
  c1->SetFrameBorderMode(0);
  c1->SetFrameBorderMode(0);

TFile *nominal_f  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/outHistFile_again_ph_dRly.root");
TH1F *nominal = (TH1F*)nominal_f->Get ("truth_distribution"); // nominal 


TFile *reweighted  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/Results_Step5_Stress_v11_100_300John_N_ph_dRly.root");
TH1F *reweight = (TH1F*)reweighted->Get ("truth_distribution"); // positive reweighted 


TFile *reweighted_neg  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/Results_Step5_Stress_v11_100_300John_N_minus_ph_dRly.root");
TH1F *reweight_neg = (TH1F*)reweighted_neg->Get ("truth_distribution"); // positive reweighted


double xbins_5[] = {20,  35,  50, 65, 80, 95, 110, 140 ,180, 300, 500} , ybins_5[] = {20,  35,  50, 65, 80, 95, 110, 140 ,180, 300, 500} ;
const int xbinnum_5 = sizeof(xbins_5)/sizeof(Double_t) - 1, ybinnum_5 = sizeof(ybins_5)/sizeof(Double_t) - 1;


TH1D *reweighted_unfolded = definevar1dHistogram("", xbinnum_5, xbins_5, " p_{T}(#gamma) [GeV]", kBlue); // Unfolded Histo
TH1D *reweighted_unfolded_minus = definevar1dHistogram("", xbinnum_5, xbins_5, " p_{T}(#gamma) [GeV]", kBlue); // Unfolded Histo


nominal -> Sumw2() ;
reweighted_unfolded -> Sumw2();
reweighted_unfolded_minus -> Sumw2();

double array[] = {0.00000000000, 682422.29, 391200.70, 250910.339, 172986.067, 125314.199, 93333.984, 125036.149, 94085.200, 89659.440, 14985.599};

for (int i = 0; i < 11; i++)
{
  reweighted_unfolded-> SetBinContent(i,array[i]);

}

TH1* ratio = (TH1*)reweighted_unfolded->Clone();
TH1* ratio_1 = (TH1*)reweight->Clone();


ratio -> Sumw2() ;
ratio_1 -> Sumw2();


ratio -> Divide(nominal);
ratio_1 -> Divide(nominal);


ratio ->GetYaxis()->SetRangeUser(0,2) ;
ratio -> Draw("E");
ratio_1 -> SetLineColor(kRed) ;
ratio_1 -> SetLineStyle(2) ;
ratio_1 -> SetMarkerColor(kRed) ;
ratio_1 ->SetMarkerStyle(105);
ratio_1 ->SetMarkerSize(1);
ratio_1 -> Draw("Same HistE") ;



double array_minus[] = {0.00000000000, 509581.70, 310504.59, 211597.198, 154949.760, 119201.31, 94272.015, 138197.850, 119744.79, 159394.56, 59942.4};

for (int i = 0; i < 11; i++)
{
  reweighted_unfolded_minus-> SetBinContent(i,array_minus[i]);

}

TH1* ratio_minus = (TH1*)reweighted_unfolded_minus->Clone();
TH1* ratio_1_minus = (TH1*)reweight_neg->Clone();


ratio_minus -> Sumw2() ;
ratio_1_minus -> Sumw2();


ratio_minus -> Divide(nominal);
ratio_1_minus -> Divide(nominal);

ratio_minus -> SetLineColor(9);
ratio_minus -> Draw("SAME E");

ratio_1_minus -> SetLineColor(8) ;
ratio_1_minus -> SetLineStyle(2) ;
ratio_1_minus -> SetMarkerColor(8) ;
ratio_1_minus ->SetMarkerStyle(105);
ratio_1_minus ->SetMarkerSize(1);
ratio_1_minus -> Draw("Same HistE") ;









}



void addOverflow(TH1D *h)
{
  UInt_t entries = h->GetEntries();
  Int_t nbinsx = h->GetNbinsX();
  Double_t overflow = h->GetBinContent(nbinsx+1);
  Double_t sum = h->GetBinContent(nbinsx) + overflow;
  h->SetBinContent( nbinsx, sum);
  h->SetBinContent( nbinsx+1, 0);
  h->SetEntries(entries);
}

void addUnderflow(TH1D *h)
{
  UInt_t entries = h->GetEntries();
  Double_t underflow = h->GetBinContent(0);
  Double_t sum = h->GetBinContent(1) + underflow;
  h->SetBinContent( 1, sum);
  h->SetBinContent( 0, 0);
  h->SetEntries(entries);
}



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

