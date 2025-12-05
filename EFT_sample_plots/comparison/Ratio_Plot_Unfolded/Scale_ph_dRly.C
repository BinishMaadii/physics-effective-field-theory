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

gStyle->SetOptStat(0);
gStyle->SetErrorX(0.);
TFile *nominal_f  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/outHistFile_v11_new_stress_ph_dRly.root");
TH1F *nominal = (TH1F*)nominal_f->Get ("truth_distribution"); // nominal 


TFile *reweighted  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/Results_Step5_Stress_v11_new_ph_dRly.root"); //Results_Step5_Stress_v11_100_300John_N_ph_dRly.root");
TH1F *reweight = (TH1F*)reweighted->Get ("truth_distribution"); // positive reweighted 


TFile *reweighted_neg  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/Results_Step5_Stress_v11_new_minus_ph_dRly.root");  // Results_Step5_Stress_v11_100_300John_N_minus_ph_dRly.root");
TH1F *reweight_neg = (TH1F*)reweighted_neg->Get ("truth_distribution"); // negative reweighted


double xbins_min_dRly[] = {1.0, 1.2, 1.4, 1.6, 1.8, 2.0, 2.2, 2.4, 2.6, 6.0} , ybins_min_dRly[] = {1.0, 1.2, 1.4, 1.6, 1.8, 2.0, 2.2, 2.4, 2.6, 6.0} ;
const int xbinnum_min_dRly = sizeof(xbins_min_dRly)/sizeof(Double_t) - 1, ybinnum_min_dRly = sizeof(ybins_min_dRly)/sizeof(Double_t) - 1;



TH1D *reweighted_unfolded =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "#DeltaR(#gamma,l)", kBlue); // Unfolded Histo
TH1D *reweighted_unfolded_minus =definevar1dHistogram("", xbinnum_min_dRly, xbins_min_dRly, "#DeltaR(#gamma,l)", kBlue); // Unfolded Histo


nominal -> Sumw2() ;
reweighted_unfolded -> Sumw2();
reweighted_unfolded_minus -> Sumw2();

//double array[] = {0.00000000000, 130392.51, 141129.08, 148444.800,  153859.129, 156469.564, 158048.017, 158549.382, 157155.128, 436480.33};

double array[] = {0.00000000000, 206822.300, 222474.41, 235051.94,  242563.44, 247409.616, 249881.350, 248900.666, 248691.89, 693316.16};
for (int i = 0; i < 10; i++)
{
  reweighted_unfolded-> SetBinContent(i,array[i]);

}

TH1* ratio = (TH1*)reweighted_unfolded->Clone();
TH1* ratio_1 = (TH1*)reweight->Clone();


ratio -> Sumw2() ;
ratio_1 -> Sumw2();


ratio -> Divide(nominal); // reweighted unfolded / nominal 
ratio_1 -> Divide(nominal); // reweighted nominal /nominal 


ratio ->GetYaxis()->SetRangeUser(0,2) ;
ratio -> SetLineColor(kBlue) ;

ratio -> Draw("hist E");
ratio_1 -> SetMarkerColor(kRed) ;
ratio_1 ->SetMarkerStyle(105);
ratio_1 ->SetMarkerSize(1);
ratio_1 -> Draw("Same HistE") ;



//double array_minus[] = {0.00000000000, 103146.008, 119416.91, 134307.19, 148814.716, 161771.99, 174685.000, 187377.104, 198668.201, 1060023.6};

double array_minus[] = {0.00000000000, 163604.227, 188247.58, 212666.050, 234610.550, 255796.38, 276184.09, 294154.156, 314383.785, 1683767.833};
for (int i = 0; i < 10; i++)
{
  reweighted_unfolded_minus-> SetBinContent(i,array_minus[i]);

}

TH1* ratio_minus = (TH1*)reweighted_unfolded_minus->Clone();
TH1* ratio_1_minus = (TH1*)reweight_neg->Clone();


ratio_minus -> Sumw2() ;
ratio_1_minus -> Sumw2();


ratio_minus -> Divide(nominal);
ratio_1_minus -> Divide(nominal);

ratio_minus -> SetLineColor(kOrange+7);
ratio_minus -> Draw("SAME hist E");

ratio_1_minus -> SetMarkerColor(8) ;
ratio_1_minus ->SetMarkerStyle(105);
ratio_1_minus ->SetMarkerSize(1);
ratio_1_minus -> Draw("Same E") ;


TLine *l = new TLine(1,1,6,1); //(-0.821936,-3.42378,5.17389,2.57518) ;
l->SetLineColor(kGray);
l->SetLineWidth(2);
l->SetLineStyle(2);
l -> Draw ();



TLegend *leg = new TLegend(0.176235,0.630155,0.326435,0.833763,NULL,"brNDC"); // if ph_eta


 leg->SetFillColor(0);
 leg->SetBorderSize(0);
 leg->SetTextFont(42);
 leg->SetTextSize(0.035);
 leg->SetLineColor(1);
 leg->SetLineStyle(1);
 leg->SetLineWidth(1);
 leg->AddEntry(ratio_1,"Truth(1+X)","p");//"lpe");
 leg->AddEntry(ratio,"Reco(1+X)","l");
 leg->AddEntry(ratio_1_minus,"Truth(1-X)","p");
 leg->AddEntry(ratio_minus,"Reco(1-X)","l");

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




c1 -> SaveAs("Stress_test_ph_dRly_20_07_21.pdf");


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

