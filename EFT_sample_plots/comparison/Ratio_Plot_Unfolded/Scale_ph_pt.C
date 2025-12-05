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
    void Scale_ph_pt()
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

TFile *nominal_f  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/outHistFile_v11_new_stress_ph_pt.root"); //outHistFile_again_ph_pt.root");
TH1F *nominal = (TH1F*)nominal_f->Get ("truth_distribution"); // nominal 


TFile *reweighted  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/Results_Step5_Stress_v11_new_ph_pt.root");  //Results_Step5_Stress_v11_100_300John_N_ph_pt.root");
TH1F *reweight = (TH1F*)reweighted->Get ("truth_distribution"); // positive reweighted 


TFile *reweighted_neg  = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/Unfolding_eff/Unfolding/Results_Step5_Stress_v11_new_minus_ph_pt.root"); //Results_Step5_Stress_v11_100_300John_N_minus_ph_pt.root");
TH1F *reweight_neg = (TH1F*)reweighted_neg->Get ("truth_distribution"); // positive reweighted


double xbins_5[] = {20,  35,  50, 65, 80, 95, 110, 140 ,180, 300, 500} , ybins_5[] = {20,  35,  50, 65, 80, 95, 110, 140 ,180, 300, 500} ;
const int xbinnum_5 = sizeof(xbins_5)/sizeof(Double_t) - 1, ybinnum_5 = sizeof(ybins_5)/sizeof(Double_t) - 1;


TH1D *reweighted_unfolded = definevar1dHistogram("", xbinnum_5, xbins_5, " p_{T}(#gamma) [GeV]", kBlue); // Unfolded Histo
TH1D *reweighted_unfolded_minus = definevar1dHistogram("", xbinnum_5, xbins_5, " p_{T}(#gamma) [GeV]", kBlue); // Unfolded Histo


nominal -> Sumw2() ;
reweighted_unfolded -> Sumw2();
reweighted_unfolded_minus -> Sumw2();

//double array[] = {0.00000000000, 682422.29, 391200.70, 250910.339, 172986.067, 125314.199, 93333.984, 125036.149, 94085.200, 89659.440, 14985.599};

double array[] = {0.00000000000, 1073304.68, 618411.831, 399223.180, 275487.929, 199150.125, 147941.574, 198129.15, 149490.88, 142644.240, 23762.80};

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

/*
ratio ->GetYaxis()->SetRangeUser(0,2) ;
ratio -> Draw("E");
ratio_1 -> SetLineColor(kRed) ;
ratio_1 -> SetLineStyle(2) ;
ratio_1 -> SetMarkerColor(kRed) ;
ratio_1 ->SetMarkerStyle(105);
ratio_1 ->SetMarkerSize(1);
ratio_1 -> Draw("Same HistE") ;
*/
ratio ->GetYaxis()->SetRangeUser(0,2) ;
ratio -> SetLineColor(kBlue) ;
ratio -> Draw("hist E");
ratio_1 -> SetMarkerColor(kRed) ;
ratio_1 ->SetMarkerStyle(105);
ratio_1 ->SetMarkerSize(1);
ratio_1 -> Draw("Same HistE") ;



//double array_minus[] = {0.00000000000, 509581.70, 310504.59, 211597.198, 154949.760, 119201.31, 94272.015, 138197.850, 119744.79, 159394.56, 59942.4};

double array_minus[] = {0.00000000000, 801463.3199, 490847.05, 336672.08, 246764.07, 189435.48, 149428.42, 218984.84, 190261.11, 253589.75, 95051.104};

for (int i = 0; i < 11; i++)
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


TLine *l = new TLine(20,1,500,1); //(-0.821936,-3.42378,5.17389,2.57518) ;
l->SetLineColor(kGray);
l->SetLineWidth(2);
l->SetLineStyle(2);
l -> Draw ();





        TLatex *   tex = new TLatex(0.5,0.5,"");
        tex = new TLatex(0.678905,0.83634,"#sqrt{s} = 13 TeV, 139 fb^{-1}");
        tex->SetNDC();
        tex->SetTextFont(73);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        //tex->Draw();
//        tex = new TLatex(0.578905,0.786082,"ljets");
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
       // tex->Draw();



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
 leg->AddEntry(ratio_1,"Unfolded(1+X)/nominal truth","p");//"lpe");
 leg->AddEntry(ratio,"Truth(1+X)/nominal truth","l");
 leg->AddEntry(ratio_1_minus,"Unfolded(1-X)/nominal truth","p");
 leg->AddEntry(ratio_minus,"Truth(1-X)/nominal truth","l");

 leg -> Draw ();

c1 -> SaveAs("Stress_test_ph_pt_31_08_22.pdf");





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

