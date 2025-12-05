#include <TMath.h>
#include <TGraph2DErrors.h>
#include <TRandom.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <TF2.h>
 
void CtB_CtG_graph()
{
   TCanvas *c1 = new TCanvas("c1","data",1200,900);  
  c1->Range(-1.335008,-1154.067,1.331658,9580.143);
  c1->SetFillColor(0);
  c1->SetBorderMode(0);
  c1->SetBorderSize(2);
  c1->SetTickx(1);
  c1->SetTicky(1);
  c1->SetLeftMargin(10.12);
  c1->SetRightMargin(0.12);
  c1->SetFrameBorderMode(0);



TFile *f_readerSM = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412194_CtB_0_CtG_0_CtW_0/PL1_412194_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");


  TFile *file_EFT_CtB_p_CtG_p_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412197_CtB_p_CtG_p_CtW_0/PL1_412197_ptag4161_newcuts_ttgamma_nominal.root");
  TFile *file_EFT_CtB_p2_CtG_0_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412198_CtB_p2_CtG_0_CtW_0/PL1_412198_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

  TFile *file_EFT_CtB_n1_CtG_0_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412200_CtB_n1_CtG_0_CtW_0/PL1_412200_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

  TFile *file_EFT_CtB_0_CtG_n1_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412202_CtB_0_CtG_n1_CtW_0/PL1_412202_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

  TFile *file_EFT_CtB_0_CtG_n2_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412203_CtB_0_CtG_n2_CtW_0/PL1_412203_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

  TFile *file_EFT_CtB_0_CtG_p2_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412208_CtB_0_CtG_p2_CtW_0/PL1_412208_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

  TFile *file_EFT_CtB_n_CtG_n_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412210_CtB_n_CtG_n_CtW_0/PL1_412210_ptag4161_newcuts_ttgamma_nominal.root");

  TFile *file_EFT_CtB_p_CtG_n_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412212_CtB_p_CtG_n_CtW_0/PL1_412212_ptag4161_newcuts_ttgamma_nominal.root");

  TFile *file_EFT_CtB_p1_CtG_0_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412214_CtB_p1_CtG_0_CtW_0/PL1_412214_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

  TFile *file_EFT_CtB_0_CtG_p1_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412216_CtB_0_CtG_p1_CtW_0/PL1_412216_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

  TFile *file_EFT_CtB_n2_CtG_0_CtW_p = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412217_CtB_n2_CtG_0_CtW_p/PL1_412217_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

  TFile *file_EFT_CtB_n_CtG_p_CtW_0 = new TFile ("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412221_CtB_n_CtG_p_CtW_0/PL1_412221_ptag4161_newcuts_ttgamma_nominal.root");



TH1D *ph_pt_410382 = (TH1D*)f_readerSM->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_p_CtG_p_CtW_0  = (TH1D*)file_EFT_CtB_p_CtG_p_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_p2_CtG_0_CtW_0 = (TH1D*)file_EFT_CtB_p2_CtG_0_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_n1_CtG_0_CtW_0  = (TH1D*)file_EFT_CtB_n1_CtG_0_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_0_CtG_n1_CtW_0 = (TH1D*)file_EFT_CtB_0_CtG_n1_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_0_CtG_n2_CtW_0  = (TH1D*)file_EFT_CtB_0_CtG_n2_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_0_CtG_p2_CtW_0  = (TH1D*)file_EFT_CtB_0_CtG_p2_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_n_CtG_n_CtW_0  = (TH1D*)file_EFT_CtB_n_CtG_n_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_p_CtG_n_CtW_0  = (TH1D*)file_EFT_CtB_p_CtG_n_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_p1_CtG_0_CtW_0  = (TH1D*)file_EFT_CtB_p1_CtG_0_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_0_CtG_p1_CtW_0  = (TH1D*)file_EFT_CtB_0_CtG_p1_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_n2_CtG_0_CtW_p  = (TH1D*)file_EFT_CtB_n2_CtG_0_CtW_p->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
TH1D *ph_pt_CtB_n_CtG_p_CtW_0  = (TH1D*)file_EFT_CtB_n_CtG_p_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");


ph_pt_410382 -> Sumw2(); 
ph_pt_CtB_p_CtG_p_CtW_0 -> Sumw2(); //  = (TH1D*)file_EFT_CtB_p_CtG_p_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_p2_CtG_0_CtW_0 -> Sumw2(); //  = (TH1D*)file_EFT_CtB_p2_CtG_0_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_n1_CtG_0_CtW_0 -> Sumw2(); // = (TH1D*)file_EFT_CtB_n1_CtG_0_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_0_CtG_n1_CtW_0 -> Sumw2(); //= (TH1D*)file_EFT_CtB_0_CtG_n1_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_0_CtG_n2_CtW_0  -> Sumw2(); //= (TH1D*)file_EFT_CtB_0_CtG_n2_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_0_CtG_p2_CtW_0 -> Sumw2();  //= (TH1D*)file_EFT_CtB_0_CtG_p2_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_n_CtG_n_CtW_0 -> Sumw2();  //= (TH1D*)file_EFT_CtB_n_CtG_n_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_p_CtG_n_CtW_0 -> Sumw2();  //= (TH1D*)file_EFT_CtB_p_CtG_n_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_p1_CtG_0_CtW_0 -> Sumw2();  //= (TH1D*)file_EFT_CtB_p1_CtG_0_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_0_CtG_p1_CtW_0 -> Sumw2();  //= (TH1D*)file_EFT_CtB_0_CtG_p1_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_n2_CtG_0_CtW_p -> Sumw2();  //= (TH1D*)file_EFT_CtB_n2_CtG_0_CtW_p->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
ph_pt_CtB_n_CtG_p_CtW_0 -> Sumw2();  //= (TH1D*)file_EFT_CtB_n_CtG_p_CtW_0->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");




ph_pt_410382 -> Scale (1/ph_pt_410382->Integral());
ph_pt_CtB_p_CtG_p_CtW_0 -> Scale(1/ph_pt_CtB_p_CtG_p_CtW_0 ->Integral());
ph_pt_CtB_p2_CtG_0_CtW_0 -> Scale (1/ph_pt_CtB_p2_CtG_0_CtW_0 ->Integral());
ph_pt_CtB_n1_CtG_0_CtW_0 -> Scale (1/ph_pt_CtB_n1_CtG_0_CtW_0 ->Integral()) ;
ph_pt_CtB_0_CtG_n1_CtW_0 -> Scale (1/ph_pt_CtB_0_CtG_n1_CtW_0  ->Integral());
ph_pt_CtB_0_CtG_n2_CtW_0  -> Scale (1/ph_pt_CtB_0_CtG_n2_CtW_0 ->Integral ());
ph_pt_CtB_0_CtG_p2_CtW_0  -> Scale (1/ph_pt_CtB_0_CtG_p2_CtW_0  ->Integral());
ph_pt_CtB_n_CtG_n_CtW_0 -> Scale (1/ph_pt_CtB_n_CtG_n_CtW_0  ->Integral());
ph_pt_CtB_p_CtG_n_CtW_0  -> Scale (1/ph_pt_CtB_p_CtG_n_CtW_0  ->Integral());
ph_pt_CtB_p1_CtG_0_CtW_0  -> Scale(1/ph_pt_CtB_p1_CtG_0_CtW_0  ->Integral ());
ph_pt_CtB_0_CtG_p1_CtW_0  -> Scale (1/ph_pt_CtB_0_CtG_p1_CtW_0  ->Integral());
ph_pt_CtB_n2_CtG_0_CtW_p -> Scale (1/ph_pt_CtB_n2_CtG_0_CtW_p   ->Integral());
ph_pt_CtB_n_CtG_p_CtW_0  -> Scale (1/ph_pt_CtB_n_CtG_p_CtW_0  ->Integral());




  int nd = 12;
  int Bin = 10 ;

  Double_t x[12] = {4.6,     2.3,    -4.6,      0,       0,     0,    -4.6,     4.6,    4.6,      0,   -2.3,  -4.6  } ; // CtB
  Double_t y[12] = {0.4,       0,       0,   -0.4,    -0.2,   0.2,    -0.4,    -0.4,      0,    0.4,      0,   0.4  } ; // CtG
  Double_t z[12] = {ph_pt_CtB_p_CtG_p_CtW_0->GetBinContent(Bin),
  ph_pt_CtB_p2_CtG_0_CtW_0->GetBinContent(Bin),
  ph_pt_CtB_n1_CtG_0_CtW_0->GetBinContent(Bin),
  ph_pt_CtB_0_CtG_n1_CtW_0->GetBinContent(Bin),
  ph_pt_CtB_0_CtG_n2_CtW_0->GetBinContent(Bin),
  ph_pt_CtB_0_CtG_p2_CtW_0->GetBinContent(Bin),
  ph_pt_CtB_n_CtG_n_CtW_0->GetBinContent(Bin),
  ph_pt_CtB_p_CtG_n_CtW_0->GetBinContent(Bin),
  ph_pt_CtB_p1_CtG_0_CtW_0->GetBinContent(Bin),
  ph_pt_CtB_0_CtG_p1_CtW_0->GetBinContent(Bin),
  ph_pt_CtB_n2_CtG_0_CtW_p->GetBinContent(Bin),
  ph_pt_CtB_n_CtG_p_CtW_0-> GetBinContent(Bin)} ;


  Double_t ex[12] = {0,0,0,0,0,0,0,0,0,0,0,0};
  Double_t ey[12] = {0,0,0,0,0,0,0,0,0,0,0,0};
  Double_t ez[12] = {ph_pt_CtB_p_CtG_p_CtW_0->GetBinError(Bin),
  ph_pt_CtB_p2_CtG_0_CtW_0->GetBinError(Bin),
  ph_pt_CtB_n1_CtG_0_CtW_0->GetBinError(Bin),
  ph_pt_CtB_0_CtG_n1_CtW_0->GetBinError(Bin),
  ph_pt_CtB_0_CtG_n2_CtW_0->GetBinError(Bin),
  ph_pt_CtB_0_CtG_p2_CtW_0->GetBinError(Bin),
  ph_pt_CtB_n_CtG_n_CtW_0->GetBinError(Bin),
  ph_pt_CtB_p_CtG_n_CtW_0->GetBinError(Bin),
  ph_pt_CtB_p1_CtG_0_CtW_0->GetBinError(Bin),
  ph_pt_CtB_0_CtG_p1_CtW_0->GetBinError(Bin),
  ph_pt_CtB_n2_CtG_0_CtW_p->GetBinError(Bin),
  ph_pt_CtB_n_CtG_p_CtW_0-> GetBinError(Bin)} ; 
//  Double_t z[12] = {ph_pt_CtB_p_CtG_p_CtW_0->GetBinContent(1), ph_pt_CtB_p2_CtG_0_CtW_0->GetBinContent(1),  ph_pt_CtB_n1_CtG_0_CtW_0->GetBinContent(1), ph_pt_CtB_0_CtG_n1_CtW_0->GetBinContent(1),  ph_pt_CtB_0_CtG_n2_CtW_0->GetBinContent(1),  ph_pt_CtB_0_CtG_p2_CtW_0->GetBinContent(1),  ph_pt_CtB_n_CtG_n_CtW_0->GetBinContent(1), ph_pt_CtB_p_CtG_n_CtW_0->GetBinContent(1), ph_pt_CtB_p1_CtG_0_CtW_0->GetBinContent(1), ph_pt_CtB_0_CtG_p1_CtW_0->GetBinContent(1), ph_pt_CtB_n2_CtG_0_CtW_p->GetBinContent(1), ph_pt_CtB_n_CtG_p_CtW_0-> GetBinContent(1)} ;

/*

cout << "ph_pt_410382 bin value" << ph_pt_410382->GetBinContent(Bin) << "  bins =   " <<   ph_pt_410382-> GetXaxis()->GetNbins()  <<endl ;

for (int t = 0 ; t <= ph_pt_410382-> GetXaxis()->GetNbins(); t ++ )
{

cout << "ph_pt_410382 bin value  " <<  t << "=    " << ph_pt_410382->GetBinContent(t) <<endl ;

}

*/



/*
cout << "ph_pt_CtB_p_CtG_p_CtW_0->GetBinContent(1)  = " <<  ph_pt_CtB_p_CtG_p_CtW_0->GetBinContent(1) << endl; 

cout << "ph_pt_CtB_p2_CtG_0_CtW_0->GetBinContent(1)  = " <<  ph_pt_CtB_p2_CtG_0_CtW_0->GetBinContent(1) << endl;

cout << "ph_pt_CtB_n1_CtG_0_CtW_0->GetBinContent(1)  = " <<  ph_pt_CtB_n1_CtG_0_CtW_0->GetBinContent(1) << endl;

cout << "ph_pt_CtB_0_CtG_n1_CtW_0->GetBinContent(1)  = " <<  ph_pt_CtB_0_CtG_n1_CtW_0->GetBinContent(1) << endl;

cout << "ph_pt_CtB_0_CtG_n2_CtW_0->GetBinContent(1)  = " <<  ph_pt_CtB_0_CtG_n2_CtW_0->GetBinContent(1) << endl;

cout << "ph_pt_CtB_0_CtG_p2_CtW_0->GetBinContent(1)  = " <<  ph_pt_CtB_0_CtG_p2_CtW_0->GetBinContent(1) << endl;

cout << "ph_pt_CtB_n_CtG_n_CtW_0->GetBinContent(1)  = " << ph_pt_CtB_n_CtG_n_CtW_0->GetBinContent(1) << endl;

cout << "ph_pt_CtB_p_CtG_n_CtW_0->GetBinContent(1)  = " << ph_pt_CtB_p_CtG_n_CtW_0->GetBinContent(1) << endl;

cout << "ph_pt_CtB_p1_CtG_0_CtW_0->GetBinContent(1)  = " <<  ph_pt_CtB_p1_CtG_0_CtW_0->GetBinContent(1) << endl;

cout << "ph_pt_CtB_0_CtG_p1_CtW_0->GetBinContent(1)  = " <<  ph_pt_CtB_0_CtG_p1_CtW_0->GetBinContent(1) << endl;

cout << "ph_pt_CtB_n2_CtG_0_CtW_p->GetBinContent(1)  = " <<  ph_pt_CtB_n2_CtG_0_CtW_p->GetBinContent(1) << endl;


cout << "ph_pt_CtB_n_CtG_p_CtW_0->GetBinContent(1)  = " <<  ph_pt_CtB_n_CtG_p_CtW_0->GetBinContent(1) << endl;

*/


/*

  Double_t x[nd] = {2.3,     -4.6,    -4.6,    4.6,     4.6,    -4.6,    4.6,       0,   -2.3,      0,      0,   0  } ; // CtB
  Double_t y[nd] = {0,       -1.8,       0,   -1.8,     1.8,     1.8,      0,     1.8,      0,   -0.9,   -1.8,   0.9 } ; // CtW
  Double_t z[nd] = {1.4074,1.4903,  1.4154, 1.4254,  1.6207,  1.3709,  1.5084, 1.3959, 1.3617, 1.3566, 1.3589, 1.3671} ;
*/

   TRandom r;
//   TF2  *f2 = new TF2("f2","1.3599+[0]*x + [1]*y + [3]*(x*x)+ [4]*(y*y) + [2]*(x*y)",-4.6,4.6,-1.8,1.8);
	// when I used absolute cross section
/*
if (Bin == 1)
   TF2  *f2 = new TF2("f2","0.0644611+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 1 SM value 
if (Bin == 2)
   TF2  *f2 = new TF2("f2","0.0380275+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin2 SM value 
if (Bin == 3)
   TF2  *f2 = new TF2("f2","0.025638+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 3 SM value
if (Bin == 4)
   TF2  *f2 = new TF2("f2","0.017584+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 4 SM value
if (Bin == 5)
   TF2  *f2 = new TF2("f2","0.0129674+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 5 SM value
if (Bin == 6)
   TF2  *f2 = new TF2("f2","0.0101334+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 6 SM value
if (Bin == 7)
   TF2  *f2 = new TF2("f2","0.0136561+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 7 SM value
if (Bin == 8)
   TF2  *f2 = new TF2("f2","0.0115091+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 8 SM value
if (Bin == 9)
   TF2  *f2 = new TF2("f2","0.0129989+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 9 SM value
if (Bin == 10)
   TF2  *f2 = new TF2("f2","0.00389351+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 10 SM value
*/


if (Bin == 1)
   TF2  *f2 = new TF2("f2","0.305693+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 1 SM value 
if (Bin == 2)
   TF2  *f2 = new TF2("f2","0.180337+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin2 SM value 
if (Bin == 3)
   TF2  *f2 = new TF2("f2","0.121583+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 3 SM value
if (Bin == 4)
   TF2  *f2 = new TF2("f2","0.0833881+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 4 SM value
if (Bin == 5)
   TF2  *f2 = new TF2("f2","0.0614952+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 5 SM value
if (Bin == 6)
   TF2  *f2 = new TF2("f2","0.0480552+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 6 SM value
if (Bin == 7)
   TF2  *f2 = new TF2("f2","0.0647612+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 7 SM value
if (Bin == 8)
   TF2  *f2 = new TF2("f2","0.0545793+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 8 SM value
if (Bin == 9)
   TF2  *f2 = new TF2("f2","0.0616444+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 9 SM value
if (Bin == 10)
   TF2  *f2 = new TF2("f2","0.0184641+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)"); // Bin 10 SM value


//   f2->SetParameters(4.6,1.8);

   TGraph2DErrors *dte = new TGraph2DErrors(nd,x,y,z,ex,ey,ez);
   Double_t zmax = 0;
   for (Int_t i=0; i<nd; i++) {
      dte->SetPoint(i,x[i],y[i],z[i]);
       dte->SetPointError(i,ex[i],ey[i],ez[i]);
   }


/*
   TGraph2D *dte = new TGraph2D(nd,x,y,z);
   // Fill the 2D graph
   Double_t zmax = 0;
   for (Int_t i=0; i<nd; i++) {
      dte->SetPoint(i,x[i],y[i],z[i]);
   }
*/

 
   dte->Fit(f2);
   TF2 *fit2 = (TF2*)dte->FindObject("f2");



//   fit2->SetTitle("CtB and CtG");

if (Bin == 1)
fit2->SetTitle("CtB and CtG  Bin1");
if (Bin == 2)
fit2->SetTitle("CtB and CtG  Bin2");
if (Bin == 3)
fit2->SetTitle("CtB and CtG  Bin3");
if (Bin == 4)
fit2->SetTitle("CtB and CtG  Bin4");
if (Bin == 5)
fit2->SetTitle("CtB and CtG  Bin5");
if (Bin == 6)
fit2->SetTitle("CtB and CtG  Bin6");
if (Bin == 7)
fit2->SetTitle("CtB and CtG  Bin7");
if (Bin == 8)
fit2->SetTitle("CtB and CtG  Bin8");
if (Bin == 9)
fit2->SetTitle("CtB and CtG  Bin9");
if (Bin == 10)
fit2->SetTitle("CtB and CtG  Bin10");



   fit2->SetLineColor(1);
   fit2->SetLineWidth(1);
   dte -> SetMarkerStyle(20);

  TPad *pad1 = new TPad("pad1", "pad1",0,0.1,1,1);
  pad1->Draw();
  pad1->cd();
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
  pad1->Modified();

   fit2->Draw("surf1");
 //  dte->Draw("same p");
   c1->Modified();

  fit2 -> GetHistogram() ->GetXaxis()->SetTitle("CtB");
 fit2 -> GetHistogram() -> GetXaxis() -> SetTitleOffset(1.9);
 fit2 -> GetHistogram() -> GetYaxis() -> SetTitleOffset(1.9);
 fit2 -> GetHistogram() -> GetZaxis() -> SetTitleOffset(1.5);
 fit2 -> GetHistogram() ->GetYaxis()->SetTitle("CtG");
 fit2->GetXaxis()->CenterTitle();
 fit2->GetYaxis()->CenterTitle();
 fit2->GetZaxis()->CenterTitle();
 fit2 -> GetHistogram() -> GetZaxis() -> SetTitle("(1/#sigma).(d#sigma/dp_{T}(#gamma))");


if (Bin == 1)
    c1 -> SaveAs("CtB_CtG_correlation_error_norm_bin1.pdf");
if (Bin == 2)
  c1 -> SaveAs("CtB_CtG_correlation_error_norm_bin2.pdf");
if (Bin == 3)
    c1 -> SaveAs("CtB_CtG_correlation_error_norm_bin3.pdf");
if (Bin == 4)
    c1 -> SaveAs("CtB_CtG_correlation_error_norm_bin4.pdf");
if (Bin == 5)
    c1 -> SaveAs("CtB_CtG_correlation_error_norm_bin5.pdf");
if (Bin == 6)
    c1 -> SaveAs("CtB_CtG_correlation_error_norm_bin6.pdf");
if (Bin == 7)
    c1 -> SaveAs("CtB_CtG_correlation_error_norm_bin7.pdf");
if (Bin == 8)
    c1 -> SaveAs("CtB_CtG_correlation_error_norm_bin8.pdf");
if (Bin == 9)
    c1 -> SaveAs("CtB_CtG_correlation_error_norm_bin9.pdf");
if (Bin == 10)
    c1 -> SaveAs("CtB_CtG_correlation_error_norm_bin10.pdf");

}
