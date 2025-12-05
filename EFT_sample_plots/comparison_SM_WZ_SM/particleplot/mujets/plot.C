TCanvas *c1 = new TCanvas("c1","Shower_Shape_Variables",800,800);

#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <math.h>
#include <TH1D.h>
#include <THStack.h>


//TH1F * definevar1dHistogram(TString hname, int xbinnum_5, double xbins_5[], TString xtitle, int color);
TH1F * definevar1dHistogram(TString hname, int xbinnum_5, float xbins_5[], TString xtitle, int color = kBlue)
{
 TH1F *h = new TH1F(hname, hname, xbinnum_5, xbins_5);
 h->Sumw2();
 h->GetXaxis()->SetTitle(xtitle);
 h->GetXaxis()->SetTitleOffset(1.20);
 h->SetLineColor(color);
 h->SetLineWidth(2.);
 return h;
}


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
float xbins_5[] = {0,1,2,3,4,5,6,7,8,9};
//float xbins_5[] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19} ; 
const int xbinnum_5 = sizeof(xbins_5)/sizeof(Float_t) - 1; 

//TH1F *h_final = new TH1F("hfinal","cutflow_particle_level NLO",20,0,20);

TH1F *h_final =definevar1dHistogram("", xbinnum_5, xbins_5, "cutflow_particle_level NLO", kBlue); 

TH1F *h_2 =definevar1dHistogram("", xbinnum_5, xbins_5, "cutflow_particle_level", kBlue); 
//TH1F *h2 = new TH1F("h2","cutflow_particle_level ljets",20,0,20);

TH1F *h_final_2015 = (TH1F*)h_final->Clone(); 
TH1F *h_final_2016 = (TH1F*)h_final->Clone();
TH1F *h_final_2017 = (TH1F*)h_final->Clone();
TH1F *h_final_added = (TH1F*)h_final->Clone();
TH1F *h_final_2015_2016 = (TH1F*)h_final->Clone();

TH1F *h_2_2015 = (TH1F*)h_2->Clone();
TH1F *h_2_2016 = (TH1F*)h_2->Clone();
TH1F *h_2_2017 = (TH1F*)h_2->Clone();
TH1F *h_2_added = (TH1F*)h_2->Clone();
TH1F *h_2_2015_2016 = (TH1F*)h_2->Clone();

for (int process  = 1 ; process < 27 ; process ++ )
{



  if (process < 5)
 {
  sprintf ( file_out_2017, "/eos/home-b/bbatool/soft_link_for_EFT_new_ptag/412194_MC16d_link/412194_MC16d.user.bbatool.23295915._00000%d.output.root",process);
  TFile *TrFile_reco  = TFile::Open(file_out_2017);

h_ejet = (TH1F*)TrFile_reco->Get("PL_mujets/cutflow_particle_level");
for (int i = 1; i <= h_ejet->GetXaxis()->GetNbins(); i++) {
double binContent = h_ejet->GetBinContent(i);
h_2_2017 -> SetBinContent(i,binContent);
}

} 

  if (process < 4)
  {sprintf ( file_out_2018, "/eos/home-b/bbatool/soft_link_for_EFT_new_ptag/412194_MC16e_link/412194_MC16e.user.bbatool.23296340._00000%d.output.root",process);
  TFile *TrFile_reco  = TFile::Open(file_out_2018);
h_ejet = (TH1F*)TrFile_reco->Get("PL_mujets/cutflow_particle_level");
for (int i = 1; i <= h_ejet->GetXaxis()->GetNbins(); i++) {
double binContent = h_ejet->GetBinContent(i);
h_2 -> SetBinContent(i,binContent);
}

/*
  sprintf ( file_out_2016, "/eos/home-b/bbatool/soft_link_for_EFT_new_ptag/412194_MC16a_link/412194_MC16a.user.bbatool.23296446._00000%d.output.root",process);
  TrFile_reco  = TFile::Open(file_out_2016);
h_ejet = (TH1F*)TrFile_reco->Get("PL_mujets/cutflow_particle_level");
for (int i = 1; i <= h_ejet->GetXaxis()->GetNbins(); i++) {
double binContent = h_ejet->GetBinContent(i);
h_2_2016 -> SetBinContent(i,binContent);
}

*/
  sprintf ( file_out_2015, "/eos/home-b/bbatool/soft_link_for_EFT_new_ptag/412194_MC16a_link/412194_MC16a.user.bbatool.23296446._00000%d.output.root",process);
   TrFile_reco  = TFile::Open(file_out_2015);

h_ejet = (TH1F*)TrFile_reco->Get("PL_mujets/cutflow_particle_level");
for (int i = 1; i <= h_ejet->GetXaxis()->GetNbins(); i++) {
double binContent = h_ejet->GetBinContent(i);
h_2_2015 -> SetBinContent(i,binContent);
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
h_e = (TH1F*)TrFile_reco->Get("PL_mujets/cutflow_particle_level");
for (int i = 1; i <= h_e->GetXaxis()->GetNbins(); i++) {
double binContent = h_e->GetBinContent(i);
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
h_e = (TH1F*)TrFile_reco->Get("PL_mujets/cutflow_particle_level");
for (int i = 1; i <= h_e->GetXaxis()->GetNbins(); i++) {
double binContent = h_e->GetBinContent(i);
h_final_2017 -> SetBinContent(i,binContent);
}
}


/*

if(process < 10)
sprintf ( file_out_2016, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16a_NLO_prod_link/412112_MC16a_NLO_prod.user.bbatool.23301443._00000%d.output.root",process);
if(process > 9 && process != 11 && process !=12 && process !=13 && process != 14 && process != 16 && process != 17 )
sprintf ( file_out_2016, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16a_NLO_prod_link/412112_MC16a_NLO_prod.user.bbatool.23301443._0000%d.output.root",process);

TFile *TrFile_reco  = TFile::Open(file_out_2016);
h_e = (TH1F*)TrFile_reco->Get("PL_mujets/cutflow_particle_level");

for (int i = 1; i <= h_e->GetXaxis()->GetNbins(); i++) {
double binContent = h_e->GetBinContent(i);
h_final_2016 -> SetBinContent(i,binContent);
}
*/

if(process < 10)
sprintf ( file_out_2015, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16a_NLO_prod_link/412112_MC16a_NLO_prod.user.bbatool.23301443._00000%d.output.root",process);
if(process > 9 && process != 11 && process !=12 && process !=13 && process != 14 && process != 16 && process != 17)
sprintf ( file_out_2015, "/eos/home-b/bbatool/soft_link_for_TOPQ1_NLO_prod/412112_MC16a_NLO_prod_link/412112_MC16a_NLO_prod.user.bbatool.23301443._0000%d.output.root",process);

TFile *TrFile_reco_2015  = TFile::Open(file_out_2015);
h_e = (TH1F*)TrFile_reco_2015->Get("PL_mujets/cutflow_particle_level");
for (int i = 1; i <= h_e->GetXaxis()->GetNbins(); i++) {
double binContent = h_e->GetBinContent(i);
h_final_2015 -> SetBinContent(i,binContent);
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


 leg->AddEntry(h_2_added,"SM_EFT","F");//"lpe");
// leg->AddEntry(h_final_added,"NLO_prod","F");
h_final -> SetLineColor(kRed);
h_final_2016  -> SetLineColor(kGreen);
h_final_added -> SetLineColor(kMagenta);
h_final_2017 -> SetLineColor(kYellow);


h_final -> SetLineColor(kRed);
h_final_2015_2016  -> SetLineColor(kGreen+3);
//h_final_added -> SetLineColor(kMagenta);
h_final_added -> SetLineColor(kBlue);
h_final_2017 -> SetLineColor(kBlue);


h_final_added -> Add(h_final);
h_final_added -> Add(h_final_2015);
h_final_added -> Add(h_final_2016);
h_final_added -> Add(h_final_2017);



/*
h_final_added -> Add(h_final);
h_final_added -> Add(h_final_2015);
h_final_added -> Add(h_final_2016);
h_final_added -> Add(h_final_2017);

c1 -> Divide(2,2);
h_final_2015_2016 -> Add(h_final_2015);
h_final_2015_2016 -> Add(h_final_2016);

c1 -> Update();
c1-> cd(1);
h_final_2015_2016 -> GetXaxis()-> SetTitle("2015-2016");
h_final_2015_2016 -> Draw("text");

c1-> Update();
c1->cd(2);
h_final -> Draw("text");
h_final-> GetXaxis()-> SetTitle("2018");
c1-> Update();
c1->cd(3);
h_final_2017 -> Draw("text");
h_final_2017 -> GetXaxis()-> SetTitle("2017");
c1-> Update();
c1->cd(4);

h_final_added -> Add(h_final);
h_final_added -> Add(h_final_2017);
h_final_added -> GetXaxis()-> SetTitle("all");
h_final_added  -> Draw("text");

*/



h_2 -> SetLineColor(kRed);
h_2_2015_2016  -> SetLineColor(kGreen+3);
h_2_added -> SetLineColor(kMagenta);
h_2_2017 -> SetLineColor(kBlue);


h_2_added -> Add(h_2);
h_2_added -> Add(h_2_2015);
h_2_added -> Add(h_2_2016);
h_2_added -> Add(h_2_2017);
/*
c1 -> Divide(2,2);
h_2_2015_2016 -> Add(h_2_2015);
h_2_2015_2016 -> Add(h_2_2016);

c1 -> Update();
c1-> cd(1);
h_2_2015_2016 -> GetXaxis()-> SetTitle("2015-2016");
h_2_2015_2016 -> Draw("text");

c1-> Update();
c1->cd(2);
h_2 -> Draw("text");
h_2-> GetXaxis()-> SetTitle("2018");
c1-> Update();
c1->cd(3);
h_2_2017 -> Draw("text");
h_2_2017 -> GetXaxis()-> SetTitle("2017");
c1-> Update();
c1->cd(4);
*/
//h_2_added -> Add(h_2);
//h_2_added -> Add(h_2_2017);
//h_2_added -> GetXaxis()-> SetTitle("all");
//h_2_added  -> Draw("text"); 

h_2_added -> Scale(1/h_2_added->GetBinContent(1));
h_final_added -> Scale(1/h_final_added->GetBinContent(1)) ;
//h_2_added -> Scale(h_2_added->GetBinContent(1)/h_2_added -> Integral());
//h_final_added -> Scale(h_final_added->GetBinContent(1)/h_final_added-> Integral());
//h_2_added -> Scale(h_2_added->GetBinContent(1)/h_2_added -> GetEntries());
//h_final_added -> Scale(h_final_added->GetBinContent(1)/h_final_added-> GetEntries());
h_2_added  -> Draw ("text");
cout << "h_final = " <<  h_final -> Integral()  << " h_final_2015 = "  << h_final_2015->Integral()  << " h_final_2016  =  "  << h_final_2016->Integral()   << " h_final_2017  =  "  << h_final_2017->Integral()  <<  "h_final_added  = "  << h_final_added -> Integral() << endl; 

cout << " ============= " << endl; 

cout << "h_2 = " <<  h_2 -> Integral()  << " h_2_2015 = "  << h_2_2015->Integral()  << " h_2_2016  =  "  << h_2_2016->Integral()   << " h_2_2017  =  "  << h_2_2017->Integral()  <<  "h_2_added  = "  << h_2_added -> Integral() << endl;
//h_final_added  -> Draw("text");

leg -> Draw();

h_final ->GetXaxis()->SetLabelSize(.023);
h_final ->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_final ->GetXaxis()->SetBinLabel(2,"GRL") ;
h_final ->GetXaxis()->SetBinLabel(3,"GOODCALO") ;
h_final ->GetXaxis()->SetBinLabel(4,"PRIVTX") ;
h_final ->GetXaxis()->SetBinLabel(5,"RECO_LEVEL") ;
h_final ->GetXaxis()->SetBinLabel(6,"RUN_NUMBER") ;
h_final ->GetXaxis()->SetBinLabel(7,"GTRIGDEC") ;
h_final ->GetXaxis()->SetBinLabel(8,"EL_N 27000 >= 1") ;
h_final ->GetXaxis()->SetBinLabel(9,"JETCleanLooseBad") ;
h_final ->GetXaxis()->SetBinLabel(10,"JET_N 25000 >= 4") ;
h_final ->GetXaxis()->SetBinLabel(11,"JET_N_BTAG DL1r") ;
h_final ->GetXaxis()->SetBinLabel(12,"ELEC_N 25000 == 1") ;
h_final ->GetXaxis()->SetBinLabel(13,"MU_N 25000 == 0") ;
h_final ->GetXaxis()->SetBinLabel(14,"GTRIGMATCH") ;
h_final ->GetXaxis()->SetBinLabel(15,"NOBadMuon") ;
h_final ->GetXaxis()->SetBinLabel(16,"PH_N 20000 >= 1") ;
h_final ->GetXaxis()->SetBinLabel(17,"PH_N 20000 == 1") ;
h_final ->GetXaxis()->SetBinLabel(18,"KLFitterkMuon") ;
h_final ->GetXaxis()->SetBinLabel(19,"SAVE") ;


h_final_2015_2016->GetXaxis()->SetLabelSize(.023);
h_final_2015_2016->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(2,"GRL") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(3,"GOODCALO") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(4,"PRIVTX") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(5,"RECO_LEVEL") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(6,"RUN_NUMBER") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(7,"GTRIGDEC") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(8,"EL_N 27000 >= 1") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(9,"JETCleanLooseBad") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(10,"JET_N 25000 >= 4") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(11,"JET_N_BTAG DL1r") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(12,"ELEC_N 25000 == 1") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(13,"MU_N 25000 == 0") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(14,"GTRIGMATCH") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(15,"NOBadMuon") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(16,"PH_N 20000 >= 1") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(17,"PH_N 20000 == 1") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(18,"KLFitterkMuon") ;
h_final_2015_2016->GetXaxis()->SetBinLabel(19,"SAVE") ;


h_final_2017->GetXaxis()->SetLabelSize(.023);
h_final_2017->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_final_2017->GetXaxis()->SetBinLabel(2,"GRL") ;
h_final_2017->GetXaxis()->SetBinLabel(3,"GOODCALO") ;
h_final_2017->GetXaxis()->SetBinLabel(4,"PRIVTX") ;
h_final_2017->GetXaxis()->SetBinLabel(5,"RECO_LEVEL") ;
h_final_2017->GetXaxis()->SetBinLabel(6,"RUN_NUMBER") ;
h_final_2017->GetXaxis()->SetBinLabel(7,"GTRIGDEC") ;
h_final_2017->GetXaxis()->SetBinLabel(8,"EL_N 27000 >= 1") ;
h_final_2017->GetXaxis()->SetBinLabel(9,"JETCleanLooseBad") ;
h_final_2017->GetXaxis()->SetBinLabel(10,"JET_N 25000 >= 4") ;
h_final_2017->GetXaxis()->SetBinLabel(11,"JET_N_BTAG DL1r") ;
h_final_2017->GetXaxis()->SetBinLabel(12,"ELEC_N 25000 == 1") ;
h_final_2017->GetXaxis()->SetBinLabel(13,"MU_N 25000 == 0") ;
h_final_2017->GetXaxis()->SetBinLabel(14,"GTRIGMATCH") ;
h_final_2017->GetXaxis()->SetBinLabel(15,"NOBadMuon") ;
h_final_2017->GetXaxis()->SetBinLabel(16,"PH_N 20000 >= 1") ;
h_final_2017->GetXaxis()->SetBinLabel(17,"PH_N 20000 == 1") ;
h_final_2017->GetXaxis()->SetBinLabel(18,"KLFitterkMuon") ;
h_final_2017->GetXaxis()->SetBinLabel(19,"SAVE") ;




h_final_added->GetXaxis()->SetLabelSize(.023);
h_final_added->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_final_added->GetXaxis()->SetBinLabel(2,"GRL") ;
h_final_added->GetXaxis()->SetBinLabel(3,"GOODCALO") ;
h_final_added->GetXaxis()->SetBinLabel(4,"PRIVTX") ;
h_final_added->GetXaxis()->SetBinLabel(5,"RECO_LEVEL") ;
h_final_added->GetXaxis()->SetBinLabel(6,"RUN_NUMBER") ;
h_final_added->GetXaxis()->SetBinLabel(7,"GTRIGDEC") ;
h_final_added->GetXaxis()->SetBinLabel(8,"EL_N 27000 >= 1") ;
h_final_added->GetXaxis()->SetBinLabel(9,"JETCleanLooseBad") ;
h_final_added->GetXaxis()->SetBinLabel(10,"JET_N 25000 >= 4") ;
h_final_added->GetXaxis()->SetBinLabel(11,"JET_N_BTAG DL1r") ;
h_final_added->GetXaxis()->SetBinLabel(12,"ELEC_N 25000 == 1") ;
h_final_added->GetXaxis()->SetBinLabel(13,"MU_N 25000 == 0") ;
h_final_added->GetXaxis()->SetBinLabel(14,"GTRIGMATCH") ;
h_final_added->GetXaxis()->SetBinLabel(15,"NOBadMuon") ;
h_final_added->GetXaxis()->SetBinLabel(16,"PH_N 20000 >= 1") ;
h_final_added->GetXaxis()->SetBinLabel(17,"PH_N 20000 == 1") ;
h_final_added->GetXaxis()->SetBinLabel(18,"KLFitterkMuon") ;
h_final_added->GetXaxis()->SetBinLabel(19,"SAVE") ;
h_2_added->GetXaxis()->SetLabelSize(.023);
/*
h_2_added->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_2_added->GetXaxis()->SetBinLabel(2,"GRL") ;
h_2_added->GetXaxis()->SetBinLabel(3,"GOODCALO") ;
h_2_added->GetXaxis()->SetBinLabel(4,"PRIVTX") ;
h_2_added->GetXaxis()->SetBinLabel(5,"RECO_LEVEL") ;
h_2_added->GetXaxis()->SetBinLabel(6,"RUN_NUMBER") ;
h_2_added->GetXaxis()->SetBinLabel(7,"GTRIGDEC") ;
h_2_added->GetXaxis()->SetBinLabel(8,"EL_N 27000 >= 1") ;
h_2_added->GetXaxis()->SetBinLabel(9,"JETCleanLooseBad") ;
h_2_added->GetXaxis()->SetBinLabel(10,"JET_N 25000 >= 4") ;
h_2_added->GetXaxis()->SetBinLabel(11,"JET_N_BTAG DL1r") ;
h_2_added->GetXaxis()->SetBinLabel(12,"ELEC_N 25000 == 1") ;
h_2_added->GetXaxis()->SetBinLabel(13,"MU_N 25000 == 0") ;
h_2_added->GetXaxis()->SetBinLabel(14,"GTRIGMATCH") ;
h_2_added->GetXaxis()->SetBinLabel(15,"NOBadMuon") ;
h_2_added->GetXaxis()->SetBinLabel(16,"PH_N 20000 >= 1") ;
h_2_added->GetXaxis()->SetBinLabel(17,"PH_N 20000 == 1") ;
h_2_added->GetXaxis()->SetBinLabel(18,"KLFitterkMuon") ;
h_2_added->GetXaxis()->SetBinLabel(19,"SAVE") ;

*/

h_2_added->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_2_added->GetXaxis()->SetBinLabel(2,"PRIVTX") ;
h_2_added->GetXaxis()->SetBinLabel(3,"PARTICLE_LEVEL") ;
h_2_added->GetXaxis()->SetBinLabel(4,"MU_N 23000 >= 1") ;
h_2_added->GetXaxis()->SetBinLabel(5,"JET_N 23000 >= 4") ;
h_2_added->GetXaxis()->SetBinLabel(6,"ELEC_N 23000 == 0") ;
h_2_added->GetXaxis()->SetBinLabel(7,"MU_N 23000 == 1") ;
h_2_added->GetXaxis()->SetBinLabel(8,"PH_N 17000 == 1") ;
h_2_added->GetXaxis()->SetBinLabel(9, "SAVE");

h_final_added->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_final_added->GetXaxis()->SetBinLabel(2,"PRIVTX") ;
h_final_added->GetXaxis()->SetBinLabel(3,"PARTICLE_LEVEL") ;
h_final_added->GetXaxis()->SetBinLabel(4,"MU_N 23000 >= 1") ;
h_final_added->GetXaxis()->SetBinLabel(5,"JET_N 23000 >= 4") ;
h_final_added->GetXaxis()->SetBinLabel(6,"ELEC_N 23000 == 0") ;
h_final_added->GetXaxis()->SetBinLabel(7,"MU_N 23000 == 1") ;
h_final_added->GetXaxis()->SetBinLabel(8,"PH_N 17000 == 1") ;
h_final_added->GetXaxis()->SetBinLabel(9, "SAVE");



h_2_2015_2016->GetXaxis()->SetLabelSize(.023);
h_2_2015_2016->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(2,"GRL") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(3,"GOODCALO") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(4,"PRIVTX") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(5,"RECO_LEVEL") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(6,"RUN_NUMBER") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(7,"GTRIGDEC") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(8,"EL_N 27000 >= 1") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(9,"JETCleanLooseBad") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(10,"JET_N 25000 >= 4") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(11,"JET_N_BTAG DL1r") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(12,"ELEC_N 25000 == 1") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(13,"MU_N 25000 == 0") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(14,"GTRIGMATCH") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(15,"NOBadMuon") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(16,"PH_N 20000 >= 1") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(17,"PH_N 20000 == 1") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(18,"KLFitterkMuon") ;
h_2_2015_2016->GetXaxis()->SetBinLabel(19,"SAVE") ;


h_2_2017->GetXaxis()->SetLabelSize(.023);
h_2_2017->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_2_2017->GetXaxis()->SetBinLabel(2,"GRL") ;
h_2_2017->GetXaxis()->SetBinLabel(3,"GOODCALO") ;
h_2_2017->GetXaxis()->SetBinLabel(4,"PRIVTX") ;
h_2_2017->GetXaxis()->SetBinLabel(5,"RECO_LEVEL") ;
h_2_2017->GetXaxis()->SetBinLabel(6,"RUN_NUMBER") ;
h_2_2017->GetXaxis()->SetBinLabel(7,"GTRIGDEC") ;
h_2_2017->GetXaxis()->SetBinLabel(8,"EL_N 27000 >= 1") ;
h_2_2017->GetXaxis()->SetBinLabel(9,"JETCleanLooseBad") ;
h_2_2017->GetXaxis()->SetBinLabel(10,"JET_N 25000 >= 4") ;
h_2_2017->GetXaxis()->SetBinLabel(11,"JET_N_BTAG DL1r") ;
h_2_2017->GetXaxis()->SetBinLabel(12,"ELEC_N 25000 == 1") ;
h_2_2017->GetXaxis()->SetBinLabel(13,"MU_N 25000 == 0") ;
h_2_2017->GetXaxis()->SetBinLabel(14,"GTRIGMATCH") ;
h_2_2017->GetXaxis()->SetBinLabel(15,"NOBadMuon") ;
h_2_2017->GetXaxis()->SetBinLabel(16,"PH_N 20000 >= 1") ;
h_2_2017->GetXaxis()->SetBinLabel(17,"PH_N 20000 == 1") ;
h_2_2017->GetXaxis()->SetBinLabel(18,"KLFitterkMuon") ;
h_2_2017->GetXaxis()->SetBinLabel(19,"SAVE") ;

h_2 ->GetXaxis()->SetLabelSize(.023);
h_2 ->GetXaxis()->SetBinLabel(1,"INITIAL") ;
h_2 ->GetXaxis()->SetBinLabel(2,"GRL") ;
h_2 ->GetXaxis()->SetBinLabel(3,"GOODCALO") ;
h_2 ->GetXaxis()->SetBinLabel(4,"PRIVTX") ;
h_2 ->GetXaxis()->SetBinLabel(5,"RECO_LEVEL") ;
h_2 ->GetXaxis()->SetBinLabel(6,"RUN_NUMBER") ;
h_2 ->GetXaxis()->SetBinLabel(7,"GTRIGDEC") ;
h_2 ->GetXaxis()->SetBinLabel(8,"EL_N 27000 >= 1") ;
h_2 ->GetXaxis()->SetBinLabel(9,"JETCleanLooseBad") ;
h_2 ->GetXaxis()->SetBinLabel(10,"JET_N 25000 >= 4") ;
h_2 ->GetXaxis()->SetBinLabel(11,"JET_N_BTAG DL1r") ;
h_2 ->GetXaxis()->SetBinLabel(12,"ELEC_N 25000 == 1") ;
h_2 ->GetXaxis()->SetBinLabel(13,"MU_N 25000 == 0") ;
h_2 ->GetXaxis()->SetBinLabel(14,"GTRIGMATCH") ;
h_2 ->GetXaxis()->SetBinLabel(15,"NOBadMuon") ;
h_2 ->GetXaxis()->SetBinLabel(16,"PH_N 20000 >= 1") ;
h_2 ->GetXaxis()->SetBinLabel(17,"PH_N 20000 == 1") ;
h_2 ->GetXaxis()->SetBinLabel(18,"KLFitterkMuon") ;
h_2 ->GetXaxis()->SetBinLabel(19,"SAVE") ;
c1 -> SaveAs("reco_cut_mujet_SMEFTTEXT.pdf");
//c1 -> SaveAs("reco_cut_mujet_NLOTEXT.pdf");
// c1 -> SaveAs("reco_cut_SMEFT_mujet.pdf");
//c1 -> SaveAs("reco_cut_NLO_mujet.pdf");
}
