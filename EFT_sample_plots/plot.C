TCanvas *c1 = new TCanvas("c1","Shower_Shape_Variables",800,800);

#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <math.h>
#include <TH1D.h>
#include <THStack.h>



    void plot()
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
  gStyle->SetStatY(0.9);
  gStyle->SetStatX(0.86);
  gStyle->SetOptTitle(0);

char file_out_2018  [100000];
char file_out_2017  [100000]; 
char file_out_2016  [100000];
char file_out_2015  [100000];

TH1F *h = new TH1F("h"," mujet m",20,0,20);
TH1F *h_ejet = new TH1F("h_ejet"," ejet",20,0,20);


TH1F *h_mu = new TH1F("hmu"," mujet NLO ",20,0,20);
TH1F *h_e = new TH1F("h_e"," ejet NLO ",20,0,20);


TH1F *h_final = new TH1F("hfinal","cutflow NLO",20,0,20);
TH1F *h2 = new TH1F("h2","cutflow ljets",20,0,20);


for (int process  = 1 ; process < 27 ; process ++ )
{

  if (process < 5)
 {
  sprintf ( file_out_2017, "/eos/home-b/bbatool/soft_link_for_EFT_new_ptag/412194_MC16d_link/412194_MC16d.user.bbatool.23295915._00000%d.output.root",process);
  TFile *TrFile_reco  = TFile::Open(file_out_2017);
/*
h= (TH1F*)TrFile_reco->Get("mujets_2017/cutflow");
for (int i = 0; i < h->GetXaxis()->GetNbins(); i++) {
double binContent = h->GetBinContent(i);
h2 -> SetBinContent(i,binContent);
}
*/

h_ejet = (TH1F*)TrFile_reco->Get("ejets_2017/cutflow");
for (int i = 0; i < h_ejet->GetXaxis()->GetNbins(); i++) {
double binContent = h_ejet->GetBinContent(i);
h2 -> SetBinContent(i,binContent);
}

 }




  if (process < 4)
  {sprintf ( file_out_2018, "/eos/home-b/bbatool/soft_link_for_EFT_new_ptag/412194_MC16e_link/412194_MC16e.user.bbatool.23296340._00000%d.output.root",process);
  TFile *TrFile_reco  = TFile::Open(file_out_2018);
/*
h = (TH1F*)TrFile_reco->Get("mujets_2018/cutflow");
for (int i = 0; i < h->GetXaxis()->GetNbins(); i++) {
double binContent = h->GetBinContent(i);
h2 -> SetBinContent(i,binContent);
}
*/
h_ejet = (TH1F*)TrFile_reco->Get("ejets_2018/cutflow");
for (int i = 0; i < h_ejet->GetXaxis()->GetNbins(); i++) {
double binContent = h_ejet->GetBinContent(i);
h2 -> SetBinContent(i,binContent);
}




  sprintf ( file_out_2016, "/eos/home-b/bbatool/soft_link_for_EFT_new_ptag/412194_MC16a_link/412194_MC16a.user.bbatool.23296446._00000%d.output.root",process);
  TrFile_reco  = TFile::Open(file_out_2016);
/*
h = (TH1F*)TrFile_reco->Get("mujets_2016/cutflow");
for (int i = 0; i < h->GetXaxis()->GetNbins(); i++) {
double binContent = h->GetBinContent(i);
h2 -> SetBinContent(i,binContent);
}
*/
h_ejet = (TH1F*)TrFile_reco->Get("ejets_2016/cutflow");
for (int i = 0; i < h_ejet->GetXaxis()->GetNbins(); i++) {
double binContent = h_ejet->GetBinContent(i);
h2 -> SetBinContent(i,binContent);
}



  sprintf ( file_out_2015, "/eos/home-b/bbatool/soft_link_for_EFT_new_ptag/412194_MC16a_link/412194_MC16a.user.bbatool.23296446._00000%d.output.root",process);
  TrFile_reco  = TFile::Open(file_out_2015);
/*
h = (TH1F*)TrFile_reco->Get("mujets_2015/cutflow");
for (int i = 0; i < h->GetXaxis()->GetNbins(); i++) {
double binContent = h->GetBinContent(i);
h2 -> SetBinContent(i,binContent);
}
*/

h_ejet = (TH1F*)TrFile_reco->Get("ejets_2015/cutflow");
for (int i = 0; i < h_ejet->GetXaxis()->GetNbins(); i++) {
double binContent = h_ejet->GetBinContent(i);
h2 -> SetBinContent(i,binContent);
}


 } // process condition



 // ============= NLO Part 


if (process < 23)
{
if(process < 10)
sprintf ( file_out_2018, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16e_NLO_prod_link/412112_MC16e_NLO_prod.user.bbatool.23301408._00000%d.output.root",process);
if(process > 9)
sprintf ( file_out_2018, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16e_NLO_prod_link/412112_MC16e_NLO_prod.user.bbatool.23301408._0000%d.output.root",process);
TFile *TrFile_reco  = TFile::Open(file_out_2018);
/*
h_mu = (TH1F*)TrFile_reco->Get("mujets_2018/cutflow");
for (int i = 0; i < h_mu->GetXaxis()->GetNbins(); i++) {
double binContent = h_mu->GetBinContent(i);
h_final -> SetBinContent(i,binContent);
}
*/

h_e = (TH1F*)TrFile_reco->Get("ejets_2018/cutflow");
for (int i = 0; i < h_e->GetXaxis()->GetNbins(); i++) {
double binContent = h_e->GetBinContent(i);
cout << "binContent  =  " <<  binContent << "  h_e->GetXaxis()->GetNbins()  = "  <<  h_e->GetXaxis()->GetNbins() << endl ; 

h_final -> SetBinContent(i,binContent);
}
}



if (process < 17)
{
if(process < 10)
sprintf ( file_out_2017, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16d_NLO_prod_link/412112_MC16d_NLO_prod.user.bbatool.23301883._00000%d.output.root",process);
if(process > 9)
sprintf ( file_out_2017, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16d_NLO_prod_link/412112_MC16d_NLO_prod.user.bbatool.23301883._0000%d.output.root",process);
TFile *TrFile_reco  = TFile::Open(file_out_2017);
/*
h_mu = (TH1F*)TrFile_reco->Get("mujets_2017/cutflow"); 
for (int i = 0; i < h_mu->GetXaxis()->GetNbins(); i++) {
double binContent = h_mu->GetBinContent(i);
h_final -> SetBinContent(i,binContent);
}
*/

h_e = (TH1F*)TrFile_reco->Get("ejets_2017/cutflow");
for (int i = 0; i < h_e->GetXaxis()->GetNbins(); i++) {
double binContent = h_e->GetBinContent(i);
h_final -> SetBinContent(i,binContent);
}
}




if(process < 10)
sprintf ( file_out_2016, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16a_NLO_prod_link/412112_MC16a_NLO_prod.user.bbatool.23301443._00000%d.output.root",process);
if(process > 9 && process != 11 && process !=12 && process !=13 && process != 14 && process != 16 && process != 17 )
sprintf ( file_out_2016, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16a_NLO_prod_link/412112_MC16a_NLO_prod.user.bbatool.23301443._0000%d.output.root",process);
TFile *TrFile_reco  = TFile::Open(file_out_2016);
//cout << "something found" << endl;
/*
h_mu = (TH1F*)TrFile_reco->Get("mujets_2016/cutflow");
for (int i = 0; i < h_mu->GetXaxis()->GetNbins(); i++) {
double binContent = h_mu->GetBinContent(i);
h_final -> SetBinContent(i,binContent);
}
*/

h_e = (TH1F*)TrFile_reco->Get("ejets_2016/cutflow");
for (int i = 0; i < h_e->GetXaxis()->GetNbins(); i++) {
double binContent = h_e->GetBinContent(i);
h_final -> SetBinContent(i,binContent);
}


if(process < 10)
sprintf ( file_out_2015, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16a_NLO_prod_link/412112_MC16a_NLO_prod.user.bbatool.23301443._00000%d.output.root",process);
//if(process > 9)
if(process > 9 && process != 11 && process !=12 && process !=13 && process != 14 && process != 16 && process != 17)
sprintf ( file_out_2015, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16a_NLO_prod_link/412112_MC16a_NLO_prod.user.bbatool.23301443._0000%d.output.root",process);
TrFile_reco  = TFile::Open(file_out_2015);
/*
h_mu = (TH1F*)TrFile_reco->Get("mujets_2015/cutflow");
for (int i = 0; i < h_mu->GetXaxis()->GetNbins(); i++) {
double binContent = h_mu->GetBinContent(i);
h_final -> SetBinContent(i,binContent);
}
*/

h_e = (TH1F*)TrFile_reco->Get("ejets_2015/cutflow");
for (int i = 0; i < h_e->GetXaxis()->GetNbins(); i++) {
double binContent = h_e->GetBinContent(i);
h_final -> SetBinContent(i,binContent);
}







} // for loop

//TLegend *leg = new TLegend(0.35589,0.665928,0.506266,0.868955,NULL,"brNDC");
TLegend *leg = new TLegend(0.547619,0.655744,0.697995,0.858247,NULL,"brNDC");


 leg->SetFillColor(0);
 leg->SetBorderSize(0);
 leg->SetTextFont(42);
 leg->SetTextSize(0.035);
 leg->SetLineColor(1);
 leg->SetLineStyle(1);
 leg->SetLineWidth(1);


 leg->AddEntry(h2,"SM_EFT","F");//"lpe");
 leg->AddEntry(h_final,"NLO_prod","F");
h_final -> SetLineColor(kRed);


//h2 -> Scale (1/h2->Integral());
//h_final -> Scale (1 /h_final->Integral());
//h_final -> GetXaxis()->SetRangeUser (3,19);
cout << " h2->Integral()  = " <<  h2->Integral()  <<  " h_final->Integral()  = " << h_final->Integral()  << endl; 
h_final -> Draw();
h2  -> Draw("same");

leg -> Draw();
h_final->GetXaxis()->SetLabelSize(.023);
h_final->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_final->GetXaxis()->SetBinLabel(2,"GRL") ;
h_final->GetXaxis()->SetBinLabel(3,"GOODCALO") ;
h_final->GetXaxis()->SetBinLabel(4,"PRIVTX") ;
h_final->GetXaxis()->SetBinLabel(5,"RECO_LEVEL") ;
h_final->GetXaxis()->SetBinLabel(6,"RUN_NUMBER") ;
h_final->GetXaxis()->SetBinLabel(7,"RUN_NUMBER") ;
h_final->GetXaxis()->SetBinLabel(8,"GTRIGDEC") ;
h_final->GetXaxis()->SetBinLabel(9,"EL_N 27000 >= 1") ;
h_final->GetXaxis()->SetBinLabel(10,"JETCleanLooseBad") ;
h_final->GetXaxis()->SetBinLabel(11,"JET_N 25000 >= 4") ;
h_final->GetXaxis()->SetBinLabel(12,"JET_N_BTAG DL1r") ;
h_final->GetXaxis()->SetBinLabel(13,"ELEC_N 25000 == 1") ;
h_final->GetXaxis()->SetBinLabel(14,"MU_N 25000 == 0") ;
h_final->GetXaxis()->SetBinLabel(15,"GTRIGMATCH") ;
h_final->GetXaxis()->SetBinLabel(16,"NOBadMuon") ;
h_final->GetXaxis()->SetBinLabel(17,"PH_N 20000 >= 1") ;
h_final->GetXaxis()->SetBinLabel(18,"PH_N 20000 == 1") ;
h_final->GetXaxis()->SetBinLabel(19,"KLFitterkMuon") ;
//h_final->GetXaxis()->SetBinLabel(20,"SAVE") ;
 c1 -> SaveAs("reco_cut.pdf");
}
