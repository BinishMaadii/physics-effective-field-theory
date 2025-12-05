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
    void Scale_ph_eta()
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


TFile *nominal_f  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/outHistFile_v11_new_stress_ph_eta.root");  //outHistFile_again_ph_eta.root");
TH1F *nominal = (TH1F*)nominal_f->Get ("truth_distribution"); // nominal 


TFile *reweighted  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/Results_Step5_Stress_v11_new_ph_eta.root");  //Results_Step5_Stress_v11_100_300John_N_ph_eta.root");
TH1F *reweight = (TH1F*)reweighted->Get ("truth_distribution"); // positive reweighted 


TFile *reweighted_neg  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/Results_Step5_Stress_v11_new_minus_ph_eta.root"); //Results_Step5_Stress_v11_100_300John_N_minus_ph_eta.root");
TH1F *reweight_neg = (TH1F*)reweighted_neg->Get ("truth_distribution"); // positive reweighted


//double xbins_5[] = {20,  35,  50, 65, 80, 95, 110, 140 ,180, 300, 500} , ybins_5[] = {20,  35,  50, 65, 80, 95, 110, 140 ,180, 300, 500} ;
//const int xbinnum_5 = sizeof(xbins_5)/sizeof(Double_t) - 1, ybinnum_5 = sizeof(ybins_5)/sizeof(Double_t) - 1;


double xbins_eta[] = {0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37} , ybins_eta[] = {0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37} ;
const int xbinnum_eta = sizeof(xbins_eta)/sizeof(Double_t) - 1, ybinnum_eta = sizeof(ybins_eta)/sizeof(Double_t) - 1;


TH1D *reweighted_unfolded = definevar1dHistogram("",xbinnum_eta , xbins_eta, " |#eta(#gamma)|", kBlue); // Unfolded Histo
TH1D *reweighted_unfolded_minus  =definevar1dHistogram("",xbinnum_eta , xbins_eta, " |#eta(#gamma)|", kBlue); // Unfolded Histo


nominal -> Sumw2() ;
reweighted_unfolded -> Sumw2();
reweighted_unfolded_minus -> Sumw2();

//double array[] = {0.00000000000, 410518.159, 378529.405, 336835.99, 291247.793, 242766.088, 196310.805, 220598.9704, 167512.374};
double array[] = {0.00000000000, 651508.68, 596757.84, 530819.83, 457351.60, 382977.13, 310192.39, 350496.82, 268724.474};

for (int i = 0; i < 9; i++)
{
  reweighted_unfolded-> SetBinContent(i,array[i]);

}

TH1* ratio = (TH1*)reweighted_unfolded->Clone();
TH1* ratio_1 = (TH1*)reweight->Clone();


ratio -> Sumw2() ;
ratio_1 -> Sumw2();


ratio -> Divide(nominal);
ratio_1 -> Divide(nominal);

/*
ratio ->GetYaxis()->SetRangeUser(0,2.4) ;
ratio -> Draw("E");
ratio_1 -> SetLineColor(kRed) ;
ratio_1 -> SetLineStyle(2) ;
ratio_1 -> SetMarkerColor(kRed) ;
ratio_1 ->SetMarkerStyle(105);
ratio_1 ->SetMarkerSize(1);
ratio_1 -> Draw("Same HistE") ;
*/

ratio ->GetYaxis()->SetRangeUser(0,2.4) ;
ratio -> SetLineColor(kBlue) ;
ratio -> Draw("hist E");
ratio_1 -> SetMarkerColor(kRed) ;
ratio_1 ->SetMarkerStyle(105);
ratio_1 ->SetMarkerSize(1);
ratio_1 -> Draw("Same HistE") ;





//double array_minus[] = {0.00000000000, 150247.129, 170164.59, 183230.00, 189767.915, 188211.911, 180415.194, 272627.029, 349757.108};

double array_minus[] = {0.00000000000, 238448.18, 268267.556, 288752.16, 297995.64, 296914.86, 285075.60, 433161.17, 561082.69};

for (int i = 0; i < 9; i++)
{
  reweighted_unfolded_minus-> SetBinContent(i,array_minus[i]);

}

TH1* ratio_minus = (TH1*)reweighted_unfolded_minus->Clone();
TH1* ratio_1_minus = (TH1*)reweight_neg->Clone();


ratio_minus -> Sumw2() ;
ratio_1_minus -> Sumw2();

/*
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
*/



ratio_minus -> Divide(nominal);
ratio_1_minus -> Divide(nominal);

ratio_minus -> SetLineColor(kOrange+7);
ratio_minus -> Draw("SAME hist E");

ratio_1_minus -> SetMarkerColor(8) ;
ratio_1_minus ->SetMarkerStyle(105);
ratio_1_minus ->SetMarkerSize(1);
ratio_1_minus -> Draw("Same E") ;


TLine *l = new TLine(0,1,2.37,1); //(-0.821936,-3.42378,5.17389,2.57518) ;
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

/*
 leg->AddEntry(ratio_1,"Truth(1+X)","F");//"lpe");
 leg->AddEntry(ratio,"Reco(1+X)","F");
 leg->AddEntry(ratio_minus,"Truth(1-X)","F");
 leg->AddEntry(ratio_1_minus,"Reco(1-X)","F");
*/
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
//        tex->Draw();
//        tex = new TLatex(0.385,0.786082,"ljets");
        tex= new TLatex(0.678905,0.82,"ljets");
	tex->SetNDC();
        tex->SetTextFont(73);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
        tex = new TLatex(0.385,0.83634,"#bf{#it{ATLAS}} Simulation Internal");
        tex->SetNDC();
        tex->SetTextFont(43);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
//        tex->Draw();


c1-> SaveAs("Stress_test_ph_eta_20_07_21.pdf");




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

