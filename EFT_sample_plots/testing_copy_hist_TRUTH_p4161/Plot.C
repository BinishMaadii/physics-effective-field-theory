TCanvas *c1 = new TCanvas("c1","Shower_Shape_Variables",800,800);

#include <vector>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <math.h>
#include <TH1D.h>
#include <THStack.h>


//  void plot(TString obs,TString title,TString dir){
    void Plot()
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


int CtW = 0;
int  CtW_1_8  = 0;
int  CtW_0_9 = 0;

int  CtG = 0;
int  CtG_0_04 = 0; 
int  CtG_0_02 = 0; 


int CtB = 1;
int  CtB_4_6 = 1; 
int CtB_2_3 = 0;

TFile *EFT = nullptr ;
TFile *EFT_p = nullptr ;
TH1D *h1 = nullptr ;
TH1D *h2 = nullptr; 
TH1D *h3 = nullptr ; 


int ph_pt = 0;
int ph_eta = 1;

int jet_dR = 0;
int lep_dR =  0;
int Nbjet = 0 ;
int Njet = 0;
int mass_ph_jet = 0 ;

//TFile *SM  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412194_CtB_0_CtG_0_CtW_0/PL1_412194_ptag4161_newcuts_ttgamma_nominal.root");
TFile *SM  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412194_CtB_0_CtG_0_CtW_0/PL1_412194_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

//============================

if (CtW_1_8 ==1)
{
//TFile *EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412224_CtB_0_CtG_0_CtW_n1/PL1_412224_ptag4161_newcuts_ttgamma_nominal.root"); // fine binning
//TFile *EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412215_CtB_0_CtG_0_CtW_p1/PL1_412215_ptag4161_newcuts_ttgamma_nominal.root"); // fine binning
EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412224_CtB_0_CtG_0_CtW_n1/PL1_412224_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root"); 
EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412215_CtB_0_CtG_0_CtW_p1/PL1_412215_ptag4161_expected_uncer_rel20binttgamma_nominal.root");
}



if(CtW_0_9 ==1)
{
//TFile *EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412223_CtB_0_CtG_0_CtW_n2/PL1_412223_ptag4161_newcuts_ttgamma_nominal.root");
//TFile *EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412225_CtB_0_CtG_0_CtW_p2/PL1_412225_ptag4161_newcuts_ttgamma_nominal.root");

EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412223_CtB_0_CtG_0_CtW_n2/PL1_412223_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");
EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412225_CtB_0_CtG_0_CtW_p2/PL1_412225_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

}
//===============================================



if(CtG_0_04 ==1 )
{
EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412202_CtB_0_CtG_n1_CtW_0/PL1_412202_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");
EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412216_CtB_0_CtG_p1_CtW_0/PL1_412216_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

//TFile *EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412202_CtB_0_CtG_n1_CtW_0/PL1_412202_ptag4161_newcuts_ttgamma_nominal.root");
//TFile *EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412216_CtB_0_CtG_p1_CtW_0/PL1_412216_ptag4161_newcuts_ttgamma_nominal.root");

}


if(CtG_0_02 ==1)
{
EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412203_CtB_0_CtG_n2_CtW_0/PL1_412203_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");
EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412208_CtB_0_CtG_p2_CtW_0/PL1_412208_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");


//TFile *EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412203_CtB_0_CtG_n2_CtW_0/PL1_412203_ptag4161_newcuts_ttgamma_nominal.root");
//TFile *EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412208_CtB_0_CtG_p2_CtW_0/PL1_412208_ptag4161_newcuts_ttgamma_nominal.root");

}



if(CtB_4_6 ==1)
{
EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412214_CtB_p1_CtG_0_CtW_0/PL1_412214_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");
EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412200_CtB_n1_CtG_0_CtW_0/PL1_412200_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

//TFile *EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412214_CtB_p1_CtG_0_CtW_0/PL1_412214_ptag4161_newcuts_ttgamma_nominal.root");
//TFile *EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412200_CtB_n1_CtG_0_CtW_0/PL1_412200_ptag4161_newcuts_ttgamma_nominal.root");


}


if(CtB_2_3 ==1)
{
EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412217_CtB_n2_CtG_0_CtW_p/PL1_412217_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");
EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412198_CtB_p2_CtG_0_CtW_0/PL1_412198_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

//TFile *EFT  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412217_CtB_n2_CtG_0_CtW_p/PL1_412217_ptag4161_newcuts_ttgamma_nominal.root");
//TFile *EFT_p  = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412198_CtB_p2_CtG_0_CtW_0/PL1_412198_ptag4161_newcuts_ttgamma_nominal.root");



}





//==================== photon pt ========================== 



if (ph_pt ==1)
{
h1 = (TH1D*)SM->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
h2 = (TH1D*)EFT->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
h3 = (TH1D*)EFT_p->Get ("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
}



//========================== ph eta ==============



if(ph_eta ==1)
{
  h1 = (TH1D*)SM->Get ("h_ph_etaNominal_ljet_truth_full");
  h2 = (TH1D*)EFT->Get ("h_ph_etaNominal_ljet_truth_full");
  h3 = (TH1D*)EFT_p->Get ("h_ph_etaNominal_ljet_truth_full");
} 



//================================= lep_photon dR =========================

if(lep_dR ==1)
{
TH1D *h1 = (TH1D*)SM->Get ("h_ph_dRlyNominal_ljet_truth_full");
TH1D *h2 = (TH1D*)EFT->Get ("h_ph_dRlyNominal_ljet_truth_full");
TH1D *h3 = (TH1D*)EFT_p->Get ("h_ph_dRlyNominal_ljet_truth_full");
}



if(jet_dR ==1)
{
TH1D *h1 = (TH1D*)SM->Get ("h_ph_dRyjetNominal_ljet_truth_full");
TH1D *h2 = (TH1D*)EFT->Get ("h_ph_dRyjetNominal_ljet_truth_full");
TH1D *h3 = (TH1D*)EFT_p->Get ("h_ph_dRyjetNominal_ljet_truth_full");
}



//=================================================


if(Nbjet ==1)
{
TH1D *h1 = (TH1D*)SM->Get ("Nbjet_ljets_truth_full");
TH1D *h2 = (TH1D*)EFT->Get ("Nbjet_ljets_truth_full");
TH1D *h3 = (TH1D*)EFT_p->Get ("Nbjet_ljets_truth_full");
}


if(Njet ==1)
{
TH1D *h1 = (TH1D*)SM->Get ("Njet_ljets_truth_full");
TH1D *h2 = (TH1D*)EFT->Get ("Njet_ljets_truth_full");
TH1D *h3 = (TH1D*)EFT_p->Get ("Njet_ljets_truth_full");
}


if (mass_ph_jet ==1)
{
TH1D *h1 = (TH1D*)SM->Get ("h_mass_ph_leading_jet_truth_full");
TH1D *h2 = (TH1D*)EFT->Get ("h_mass_ph_leading_jet_truth_full");
TH1D *h3 = (TH1D*)EFT_p->Get ("h_mass_ph_leading_jet_truth_full");

}



cout << " integral "<< h1->Integral() << endl; 
/*
  h1 -> Scale(1/h1->Integral());
  h2 -> Scale(1/h2->Integral()) ;
  h3 -> Scale(1/h3->Integral());
*/

h1 -> Scale(1,"width");
h2 -> Scale (1,"width");
h3 -> Scale (1,"width") ;


//h1-> Scale(1/136);
//h2-> Scale(1/136);
//h3->Scale(1/136);
//  h1 -> Scale(1.359960048/239678);
//  h2 -> Scale (1.358895024/);
//  h3 -> Scale (1.395913222/);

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
if (ph_eta ==1)
h1->GetYaxis()->SetRangeUser(0, ymax* 1.25);
if (ph_pt ==1)
{ h1->GetYaxis()->SetRangeUser(-0.0003, ymax* 1.19);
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


//  h1->Draw();
//if (mass_ph_jet)
//{h1->GetXaxis()->SetRangeUser(0,600);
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



if(ph_pt ==1)
{
 h1->GetYaxis()->SetTitle("d#sigma/dp_{T} (#gamma) [fb/GeV]");
//  h1->GetYaxis()->SetTitle("Events/GeV "); 
	  h1->GetXaxis()->SetTitle("p_{T} (#gamma) [GeV]");
}
if(ph_eta ==1)
{
h1->GetXaxis()->SetTitle("#eta(#gamma)");
h1->GetYaxis()->SetTitle("d#sigma/d#eta (#gamma) [fb]");
//h1->GetYaxis()->SetTitle("Events/unit of |#eta|");
}
if(lep_dR ==1)
{
 h1->GetXaxis()->SetTitle("(#Delta R) (#gamma,lep)");
 h1->GetYaxis()->SetTitle("d#sigma/d#Delta R(#gamma,lep)");
// h1->GetYaxis()->SetTitle("Events/unit of #Delta R(#gamma,lep)");
}
if(jet_dR ==1)
{
h1->GetXaxis()->SetTitle("#DeltaR(#gamma,jet)");
h1->GetYaxis()->SetTitle("d#sigma/d#DeltaR (#gamma,jet)");
}
if(Nbjet ==1)
{
h1->GetXaxis()->SetTitle("Nbjet");
h1->GetYaxis()->SetTitle("d#sigma/dNbjet");
}

if(Njet ==1)
{
h1->GetXaxis()->SetTitle("Njet");
h1->GetYaxis()->SetTitle("d#sigma/dNjet)");
}


if(mass_ph_jet ==1)
{
h1->GetXaxis()->SetTitle("m(ph_lead_jet)");
h1->GetYaxis()->SetTitle("d#sigma/d(m(ph_lead_jet))");
}




if(ph_pt ==1)
{
  h2->GetYaxis()->SetTitle("d#sigma/dp_{T} (#gamma) [fb/GeV]");
  h2->GetXaxis()->SetTitle("p_{T} (#gamma) [GeV]");
}
if(ph_eta ==1)
{
h2->GetXaxis()->SetTitle("#eta(#gamma) [fb]");
h2->GetYaxis()->SetTitle("d#sigma/d#eta (#gamma)");
}
if(lep_dR ==1)
{
 h2->GetXaxis()->SetTitle("(#Delta R) (#gamma,lep)");
 h2->GetYaxis()->SetTitle("d#sigma/d#Delta R(#gamma,lep)");
}
if(jet_dR ==1)
{
h2->GetXaxis()->SetTitle("#DeltaR(#gamma,jet)");
h2->GetYaxis()->SetTitle("d#sigma/d#DeltaR (#gamma,jet)");
}

if(Nbjet ==1)
{
h2->GetXaxis()->SetTitle("Nbjet");
h2->GetYaxis()->SetTitle("d#sigma/dNbjet");
} 
  
if(Njet ==1)
{ 
h2->GetXaxis()->SetTitle("Njet");
h2->GetYaxis()->SetTitle("d#sigma/dNjet)");
}
  
  
if(mass_ph_jet ==1)
{ 
h2->GetXaxis()->SetTitle("Njet");
h2->GetYaxis()->SetTitle("d#sigma/d(m(ph_lead_jet))");
} 



 h1->GetYaxis()->SetLabelFont(42);
 h1->GetYaxis()->SetLabelOffset(0.006);
 h1->GetYaxis()->SetLabelSize(0.03);
 h1->GetYaxis()->SetTitleSize(0.05);
 h1->GetYaxis()->SetTitleOffset(1.1);
 h1->GetYaxis()->SetTitleFont(42);
 h1->GetYaxis()->CenterTitle(true); 


Double_t t55=0.16, t65=0.912892; 
float tsize33=0.04; float tsize1=0.045;
TLatex *   tex3 = new TLatex(t55,t65,"ATLAS  Simulation work in progress     #sqrt[]{s} = 13 TeV");
tex3->SetNDC(); tex3->SetTextFont(42); tex3->SetTextSize(tsize1); tex3->SetLineWidth(2);  //tex3->Draw();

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


//=============================
if( CtW_1_8 ==1)
{
 leg->AddEntry(h2,"CtW= -1.8","F");
 leg->AddEntry(h3,"CtW= 1.8","F");
 leg->AddEntry(hh,"(SM - (CtW= -1.8))/SM","F");
 leg->AddEntry(hh_h3,"(SM - (CtW= 1.8))/SM", "F");
}
if(CtW_0_9==1)
{
 leg->AddEntry(h2,"CtW= -0.9","F");
 leg->AddEntry(h3,"CtW= 0.9","F");
 leg->AddEntry(hh,"(SM - (CtW= -0.9))/SM","F");
 leg->AddEntry(hh_h3,"(SM - (CtW= 0.9))/SM", "F");
}
//======================================
if(CtG_0_04 ==1)
{
 leg->AddEntry(h2,"CtG= -0.4","F");
 leg->AddEntry(h3,"CtG= 0.4","F");
 leg->AddEntry(hh,"(SM - (CtG= -0.4))/SM","F");
 leg->AddEntry(hh_h3,"(SM - (CtG= 0.4))/SM", "F");
}
if(CtG_0_02 ==1)
{
 leg->AddEntry(h2,"CtG= -0.2","F");
 leg->AddEntry(h3,"CtG= 0.2","F");
 leg->AddEntry(hh,"(SM - (CtG= -0.2))/SM","F");
 leg->AddEntry(hh_h3,"(SM - (CtG= 0.2))/SM", "F");
}
//=============================
if(CtB_4_6==1)
{
 leg->AddEntry(h2,"CtB= -4.6","F");
 leg->AddEntry(h3,"CtB= 4.6","F");
 leg->AddEntry(hh,"(SM - (CtB= -4.6))/SM","F");
 leg->AddEntry(hh_h3,"(SM - (CtB= 4.6))/SM", "F");
}
if(CtB_2_3==1)
{
 leg->AddEntry(h2,"CtB= -2.3","F");
 leg->AddEntry(h3,"CtB= 2.3","F");
 leg->AddEntry(hh,"(SM - (CtB= -2.3))/SM","F");
 leg->AddEntry(hh_h3,"(SM - (CtB= 2.3))/SM", "F");
}



//============================

//========================================
 leg->Draw();

         Double_t t1=0.71000 ,t2=0.79;
        Double_t t5=0.16, t6=0.79;
        float tsize=0.04; float tsize2=0.03;
        float tsize13=0.045;
        float tsize3 = 0.030 ;
        TLatex * tex1 = new TLatex(t1,t2,"#sqrt[]{s} = 13 TeV");
        tex1->SetNDC();
        tex1->SetTextFont(42);
        tex1->SetTextSize(tsize);
        tex1->SetLineWidth(2);
//        tex1->Draw() ;
        TLatex *   tex13 = new TLatex(t5,t6,"ATLAS Simulation work in progress");
        tex13->SetNDC();
        tex13->SetTextFont(42);
        tex13->SetTextSize(tsize13);
        tex13->SetLineWidth(2);
//        tex3->Draw();



 c1->cd();



 TPad  *pad2 = new TPad("pad2", "pad2",0,0,1,0.3);
 //gPad->SetLogy(1);
 pad2->Draw();
 pad2->cd();

 pad2->Range(-46.73368,-1.406446,353.2663,0.5209673);
 pad2->SetFillColor(0);
 pad2->SetBorderMode(0);
 pad2->SetBorderSize(0);
 pad2->SetGridy();
 pad2->SetTickx(1);
 pad2->SetTicky(1);
 pad2->SetLeftMargin(0.1168342);
 pad2->SetRightMargin(0.1331658);
 pad2->SetTopMargin(0.0328152);
 pad2->SetBottomMargin(0.492228);
 pad2->SetFrameBorderMode(0);
 pad2->SetFrameBorderMode(0);

// TH1D *hh = (TH1D*)h1->Clone();
hh->SetFillColor(kGreen);
hh_h3->SetFillColor(kOrange+8);
hh_h3->SetFillStyle(3144);
// TH1D *hh_h3 = (TH1D*)h1->Clone();
 hh_h3->SetLineColor(kRed);

 hh->Sumw2();
 hh_h3->Sumw2();
 for (int ibin=1;ibin<=hh->GetNbinsX();ibin++)
   {
     Double_t ndata  = h1->GetBinContent(ibin);
     Double_t ndata_err  = h1->GetBinError(ibin);
     Double_t nmc    = h2->GetBinContent(ibin);
     Double_t nmc_err  = h2->GetBinError(ibin);
if (ndata !=0 )
{
     Double_t bin  = (ndata-nmc)/ndata;

     Double_t num_error_p1 = sqrt((ndata_err*ndata_err)+(nmc_err*nmc_err)) ;
     Double_t den_error_p1 = ndata - nmc ;
     Double_t error =  bin * sqrt((( ndata_err/ndata )*( ndata_err/ndata)) + (( num_error_p1/den_error_p1)* (num_error_p1/den_error_p1 )));    
//     cout <<  " bin number  " <<  ibin  << "  SM = "  <<  ndata << " operator = "  << nmc <<  "hh  diff (SM - Negati operator) =   " <<   den_error_p1  << endl;

     hh->SetBinContent(ibin,bin);
     hh->SetBinError(ibin,error); }
   }
 

 for (int ibin=1;ibin<=hh_h3->GetNbinsX();ibin++)
   {
     Double_t ndata  = h1->GetBinContent(ibin);
     Double_t nmc    = h3->GetBinContent(ibin);
if(ndata!=0  )
{
     Double_t bin  = (ndata-nmc)/ndata;
     hh_h3->SetBinContent(ibin,bin);

     Double_t ndata_err  = h1->GetBinError(ibin);
     Double_t nmc_err  = h3->GetBinError(ibin);

//	cout <<  " bin number  " <<  ibin   << "   SM = "  <<  ndata << " operator = "  << nmc <<  "hh_h3 diff (SM - Posit operator) =   " << bin  << endl;
//     Double_t error = sqrt((ndata_err*ndata_err)+(nmc_err*nmc_err)) ;
//     Double_t error = bin * sqrt((( ndata_err/ndata )*( ndata_err/ndata)) + ((nmc_err/nmc)* (nmc_err/nmc )));

     Double_t num_error_p1 = sqrt((ndata_err*ndata_err)+(nmc_err*nmc_err)) ;
     Double_t den_error_p1 = ndata - nmc ;
     Double_t error =  bin * sqrt((( ndata_err/ndata )*( ndata_err/ndata)) + (( num_error_p1/den_error_p1)* (num_error_p1/den_error_p1 )));

     hh_h3->SetBinError(ibin,error);
     cout << "hh_h3 ibin =   " << error  << endl; 

}
   }

// hh->Sumw2();
// hh_h3->Sumw2();
// hh->Draw("E2");
// hh_h3->Draw("E2 ");

// hh -> Draw("E2 same");

double ymin_h3 = hh_h3->GetMinimum();
double ymin_hh=  hh -> GetMinimum();
double ymax_hh = hh -> GetMaximum();


cout << "ymax_hh  = " << ymax_hh  <<  "ymin_h3  = " << ymin_h3   << "   ymax_h3" << hh_h3->GetMaximum() <<  " ymin_hh  " << ymin_hh << endl; 
//if (ymin_h3 <  ymin_hh) 
//hh_h3->GetYaxis()->SetRangeUser(ymax_hh*(0.4), ymax_hh*(-0.1));
//hh_h3->GetYaxis()->SetRangeUser(ymin_hh*1.8, (ymax_hh*(0.1/ymax_hh))); // for dRly only
//hh->GetYaxis()->SetRangeUser(ymin_hh*1.8, ymax_hh*(-1.4)); //  for eta only 




if(ph_pt ==1)
hh->GetXaxis()->SetRangeUser(0,500);
if ((CtW_1_8 ==1) && (ph_pt ==1))
hh->GetYaxis()->SetRangeUser(ymin_h3*(1.3), (ymax_hh*(0.06/ymax_hh)));
if ((CtG_0_02 == 1 ) && ((lep_dR ==1)  || (jet_dR ==1 )  || ( ph_eta==1) || (ph_pt==1)))
hh->GetYaxis()->SetRangeUser(ymin_h3*1.5, (ymax_hh*(0.15/ymax_hh))); // CtG 004
if ((CtG_0_04  ==1 ) && ( (lep_dR==1) || (jet_dR ==1)  || (ph_eta==1) || (ph_pt ==1) ))
hh->GetYaxis()->SetRangeUser(ymin_h3*1.5, (ymax_hh*(0.2/ymax_hh))); // CtG 004
if ((CtB_4_6 ==1) && (ph_pt ==1 ) )
hh->GetYaxis()->SetRangeUser(ymin_h3*1.2, (ymax_hh*(0.3/ymax_hh))) ;
if ( (CtB_4_6==1) && (ph_eta==1))
hh->GetYaxis()->SetRangeUser(ymin_h3*2.0, (ymax_hh*(0.05/ymax_hh)));
if ((CtW_1_8 ==1) && (ph_eta == 1) )
hh->GetYaxis()->SetRangeUser(ymin_h3*1.5, (ymax_hh*(0.038/ymax_hh)));
/*
else if (jet_dR && (!CtW_1_8))
hh->GetYaxis()->SetRangeUser(ymin_hh*1.9, (ymax_hh*(0.1/ymax_hh))); // for pt only CtW
else if (CtW_1_8 && ph_pt)
hh->GetYaxis()->SetRangeUser(ymin_h3*1.15, (ymax_hh*(1.2/ymax_hh)));
else if (CtW_0_9 && jet_dR)
hh->GetYaxis()->SetRangeUser(ymin_hh*3.1, (ymax_hh*(0.1/ymax_hh)));
else if (CtW_1_8 && (Nbjet || Njet ))
hh->GetYaxis()->SetRangeUser(ymin_h3*2.45, (ymax_hh*(2/ymax_hh)));
else if ((CtG_0_02 == 1)  && (lep_dR || jet_dR  || ph_eta || ph_pt))
hh->GetYaxis()->SetRangeUser(ymin_h3*2.45, (ymax_hh*(0.2/ymax_hh))); // CtG 004
else if (CtB_4_6 && ph_pt)
hh->GetYaxis()->SetRangeUser(ymin_h3*1.2, (ymax_hh*(0.9/ymax_hh)));
else if (CtB_4_6 && ph_eta)
hh->GetYaxis()->SetRangeUser(ymin_h3*2.45, (ymax_hh*(0.2/ymax_hh)));
else if (CtB_2_3 && (ph_pt || ph_eta || lep_dR || jet_dR) )
hh->GetYaxis()->SetRangeUser(ymin_h3*2, (ymax_hh*(0.2/ymax_hh)));
else
hh->GetYaxis()->SetRangeUser(ymin_h3*2.45, (ymax_hh*(0.2/ymax_hh))); // CtG 004

*/


// hh_h3->Draw("E2");

// hh -> Draw("E2 same");


//if (mass_ph_jet)
//{hh->GetXaxis()->SetRangeUser(0,600);
//hh-> Draw();}
//else
hh -> Draw("E2");
hh_h3 -> Draw("E2 same");
  
  hh->GetXaxis()->CenterTitle(true);
  hh->GetXaxis()->SetLabelFont(42);
  hh->GetXaxis()->SetLabelSize(0.076);
  hh->GetXaxis()->SetTitleSize(0.1);
  hh->GetXaxis()->SetTitleOffset(0.9);
  hh->GetXaxis()->SetTitleFont(42);
  hh->GetXaxis()->SetLabelOffset(0.007);


if(ph_pt ==1)
 {
  hh->GetXaxis()->SetTitle("p_{T} (#gamma) [GeV]");
}
if(ph_eta ==1)
{
hh->GetXaxis()->SetTitle("#eta(#gamma)");
}
if(lep_dR ==1)
{
 hh->GetXaxis()->SetTitle("(#Delta R) (#gamma,lep)");
}
if(jet_dR ==1)
{
hh->GetXaxis()->SetTitle("#DeltaR(#gamma,jet)");
}
if(Nbjet ==1)
{
hh->GetXaxis()->SetTitle("#DeltaR(#gamma,bjet)");
}


if(Nbjet ==1)
{
hh->GetXaxis()->SetTitle("Nbjet");
} 
  
if(Njet ==1)
{ 
hh->GetXaxis()->SetTitle("Njet");
}
  
  
if(mass_ph_jet ==1)
{ 
h1->GetYaxis()->SetTitle("d#sigma/d(m(ph_lead_jet))");
} 



  hh->GetXaxis()->SetTitleFont(42);


// hh->GetYaxis()->SetTitle("(SM-EFT)/SM");

if( CtW_1_8 ==1)
{
// leg->AddEntry(h2,"CtW= -1.8","F");
// leg->AddEntry(h3,"CtW= 1.8","F");
// leg->AddEntry(hh,"(SM - (CtW= -1.8))/SM","F");
// leg->AddEntry(hh_h3,"(SM - (CtW= 1.8))/SM", "F");
hh->GetYaxis()->SetTitle("(SM - CtW)/SM");
}
if(CtW_0_9==1)
{
// leg->AddEntry(h2,"CtW= -0.9","F");
// leg->AddEntry(h3,"CtW= 0.9","F");
// leg->AddEntry(hh,"(SM - (CtW= -0.9))/SM","F");
// leg->AddEntry(hh_h3,"(SM - (CtW= 0.9))/SM", "F");
 hh->GetYaxis()->SetTitle("(SM - CtW)/SM");

}
//======================================
if(CtG_0_04 ==1)
{
// leg->AddEntry(h2,"CtG= -0.4","F");
// leg->AddEntry(h3,"CtG= 0.4","F");
// leg->AddEntry(hh,"(SM - (CtG= -0.4))/SM","F");
// leg->AddEntry(hh_h3,"(SM - (CtG= 0.4))/SM", "F");
hh->GetYaxis()->SetTitle("(SM - CtG)/SM");

}
if(CtG_0_02 ==1)
{
// leg->AddEntry(h2,"CtG= -0.2","F");
// leg->AddEntry(h3,"CtG= 0.2","F");
// leg->AddEntry(hh,"(SM - (CtG= -0.2))/SM","F");
// leg->AddEntry(hh_h3,"(SM - (CtG= 0.2))/SM", "F");
 hh->GetYaxis()->SetTitle("(SM - CtG)/SM");

}
//=============================
if(CtB_4_6==1)
{
// leg->AddEntry(h2,"CtB= -4.6","F");
// leg->AddEntry(h3,"CtB= 4.6","F");
// leg->AddEntry(hh,"(SM - (CtB= -4.6))/SM","F");
 //leg->AddEntry(hh_h3,"(SM - (CtB= 4.6))/SM", "F");
 hh->GetYaxis()->SetTitle("(SM - CtB)/SM");
}
if(CtB_2_3==1)
{
// leg->AddEntry(h2,"CtB= -2.3","F");
// leg->AddEntry(h3,"CtB= 2.3","F");
// leg->AddEntry(hh,"(SM - (CtB= -2.3))/SM","F");
// leg->AddEntry(hh_h3,"(SM - (CtB= 2.3))/SM", "F");
 hh->GetYaxis()->SetTitle("(SM - CtB)/SM");
}














 hh->GetYaxis()->CenterTitle(true);
// hh->GetYaxis()->SetNdivisions(2000);
 hh->GetYaxis()->SetLabelSize(0.076);
 hh->GetYaxis()->SetTitleSize(0.076);
 hh->GetYaxis()->SetLabelFont(42);
 hh->GetYaxis()->SetTitleFont(42);
 hh->GetYaxis()->SetTitleOffset(0.7);
 hh->GetYaxis()->SetLabelOffset(0.007) ;


 hh->SetStats(1);
 hh->SetMarkerStyle(20);
 hh->SetMarkerSize(0.9);
 hh->SetLineColor(1);

 hh_h3->SetMarkerStyle(20);
  hh_h3->SetMarkerSize(0.9);
  hh_h3->SetMarkerColor(kRed);


//gPad->RedrawAxis();

//c1->cd(); // by me now 
 pad2->Modified();
 c1->cd();
 c1->Modified();
 c1->cd();
 c1->SetSelected(c1);
 c1->ToggleToolBar();

if(ph_pt ==1)
{
if (CtW_1_8 ==1)
{c1->SaveAs("ratio_ph_pt_CtW_1_8_particle.pdf");}
if (CtW_0_9 ==1)
{c1->SaveAs("ratio_ph_pt_CtW_0_9_particle.pdf");}


if (CtG_0_04==1)
{c1->SaveAs("ratio_ph_pt_CtG_0_04_particle.pdf");}
if (CtG_0_02 == 1)
{c1->SaveAs("ratio_ph_pt_CtG_0_02_particle.pdf");}


if (CtB_4_6 ==1)
{c1->SaveAs("ratio_ph_pt_CtB_4_6_particle.pdf");}
if (CtB_2_3 ==1)
{c1->SaveAs("ratio_ph_pt_CtB_2_3_particle.pdf");}
}

//===========================================

if(ph_eta ==1)
{
if (CtW_1_8 ==1)
{c1->SaveAs("ratio_ph_eta_CtW_1_8_particle.pdf");}
if (CtW_0_9 ==1)
{c1->SaveAs("ratio_ph_eta_CtW_0_9_particle.pdf");}


if (CtG_0_04 ==1)
{c1->SaveAs("ratio_ph_eta_CtG_0_04_particle.pdf");}
if (CtG_0_02 ==1)
{c1->SaveAs("ratio_ph_eta_CtG_0_02_particle.pdf");}



if (CtB_4_6 ==1)
{c1->SaveAs("ratio_ph_eta_CtB_4_6_particle.pdf");}
if (CtB_2_3 ==1)
{c1->SaveAs("ratio_ph_eta_CtB_2_3_particle.pdf");}

}



if(jet_dR ==1)
{
if (CtW_1_8 ==1)
{c1->SaveAs("ratio_ph_jet_dR_CtW_1_8_particle.pdf");}
if (CtW_0_9 ==1)
{c1->SaveAs("ratio_ph_jet_dR_CtW_0_9_particle.pdf");}


if (CtG_0_04 ==1)
{c1->SaveAs("ratio_ph_jet_dR_CtG_0_04_particle.pdf");}
if (CtG_0_02 ==1)
{c1->SaveAs("ratio_ph_jet_dR_CtG_0_02_particle.pdf");}


if (CtB_4_6 ==1)
{c1->SaveAs("ratio_ph_jet_dR_CtB_4_6_particle.pdf");}
if (CtB_2_3 ==1)
{c1->SaveAs("ratio_ph_jet_dR_CtB_2_3_particle.pdf");}
}

if(lep_dR ==1)
{
if (CtW_1_8 ==1)
{c1->SaveAs("ratio_ph_lep_dR_CtW_1_8_particle.pdf");}
if (CtW_0_9 ==1)
{c1->SaveAs("ratio_ph_lep_dR_CtW_0_9_particle.pdf");}


if (CtG_0_04 ==1)
{c1->SaveAs("ratio_ph_lep_dR_CtG_0_04_particle.pdf");}
if (CtG_0_02 ==1)
{c1->SaveAs("ratio_ph_lep_dR_CtG_0_02_particle.pdf");}


if (CtB_4_6 ==1)
{c1->SaveAs("ratio_ph_lep_dR_CtB_4_6_particle.pdf");}
if (CtB_2_3 ==1)
{c1->SaveAs("ratio_ph_lep_dR_CtB_2_3_particle.pdf");}

}




if(Nbjet ==1)
{
if (CtW_1_8 ==1 )
{c1->SaveAs("ratio_ph_Nbjet_CtW_1_8_particle.pdf");}
if (CtW_0_9 ==1)
{c1->SaveAs("ratio_ph_Nbjet_CtW_0_9_particle.pdf");}

if (CtG_0_04 ==1)
{c1->SaveAs("ratio_ph_Nbjet_CtG_0_04_particle.pdf");}
if (CtG_0_02 ==1)
{c1->SaveAs("ratio_ph_Nbjet_CtG_0_02_particle.pdf");}


if (CtB_4_6 ==1)
{c1->SaveAs("ratio_ph_Nbjet_CtB_4_6_particle.pdf");}
if (CtB_2_3 ==1)
{c1->SaveAs("ratio_ph_Nbjet_CtB_2_3_particle.pdf");}
}



  
  


if(Njet ==1)
{
if (CtW_1_8 ==1)
{c1->SaveAs("ratio_ph_Njet_CtW_1_8_particle.pdf");}
if (CtW_0_9 ==1)
{c1->SaveAs("ratio_ph_Njet_CtW_0_9_particle.pdf");}

if (CtG_0_04 ==1)
{c1->SaveAs("ratio_ph_Njet_CtG_0_04_particle.pdf");}
if (CtG_0_02 ==1)
{c1->SaveAs("ratio_ph_Njet_CtG_0_02_particle.pdf");}


if (CtB_4_6 ==1)
{c1->SaveAs("ratio_ph_Njet_CtB_4_6_particle.pdf");}
if (CtB_2_3 ==1)
{c1->SaveAs("ratio_ph_Njet_CtB_2_3_particle.pdf");}
}



if(mass_ph_jet==1)
{
if (CtW_1_8 ==1)
{c1->SaveAs("ratio_ph_mass_ph_jet_CtW_1_8_particle.pdf");}
if (CtW_0_9 ==1)
{c1->SaveAs("ratio_ph_mass_ph_jet_CtW_0_9_particle.pdf");}

if (CtG_0_04 ==1)
{c1->SaveAs("ratio_ph_mass_ph_jet_CtG_0_04_particle.pdf");}
if (CtG_0_02 ==1)
{c1->SaveAs("ratio_ph_mass_ph_jet_CtG_0_02_particle.pdf");}


if (CtB_4_6 ==1)
{c1->SaveAs("ratio_ph_mass_ph_jet_CtB_4_6_particle.pdf");}
if (CtB_2_3 ==1)
{c1->SaveAs("ratio_ph_mass_ph_jet_CtB_2_3_particle.pdf");}
}




 }

