#include <TMath.h>
#include <TGraph2DErrors.h>
#include <TRandom.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <TF2.h>
 
void new_graph2derrorsfit()
{
//   TCanvas *c1 = new TCanvas("c1");
   TCanvas *c1 = new TCanvas("c1","data",1200,900);  
  gROOT->SetStyle("Plain");       // Switches off the ROOT default style
  gPad->UseCurrentStyle();        // this makes everything black and white,
  gROOT->ForceStyle();            // forces the style chosen above to be used,
  c1->Range(-1.335008,-1154.067,1.331658,9580.143);
  c1->SetFillColor(0);
  c1->SetBorderMode(0);
  c1->SetBorderSize(2);
  c1->SetTickx(1);
  c1->SetTicky(1);
  c1->SetLeftMargin(10.12);
  c1->SetRightMargin(0.12);
  c1->SetFrameBorderMode(0);

   //   Double_t rnd, x, y, z, ex, ey, ez;
    Double_t rnd,  ex, ey; 
   Double_t e = 0.3;
   Int_t nd = 12;

  Double_t x[12] = {2.3,     -4.6,    -4.6,    4.6,     4.6,    -4.6,    4.6,       0,   -2.3,      0,      0,   0  } ; // CtB
  Double_t y[12] = {0,       -1.8,       0,   -1.8,     1.8,     1.8,      0,     1.8,      0,   -0.9,   -1.8,   0.9 } ; // CtW
  Double_t z[12] = {1.4074,1.4903,  1.4154, 1.4254,  1.6207,  1.3709,  1.5084, 1.3959, 1.3617, 1.3566, 1.3589, 1.3671} ;
  Double_t ez[12] = {0.01,0.01,0.012,0.011,0.012,0.012,0.011,0.011,0.011,0.012,0.012,0.012};


   TRandom r;
 //  TF2  *f2 = new TF2("f2","1.3699*(([0]*sin(x)/x)*([1]*sin(y)/y))",-4.6,4.6,-1.8,1.8);
//   TF2  *f2 = new TF2("f2","1.3599+[0]*x + [1]*y + [3]*(x*x)+ [4]*(y*y) + [2]*(x*y)",-4.6,4.6,-1.8,1.8);
   TF2  *f2 = new TF2("f2","1.3599+[0]*x + [1]*y + [2]*(x*x)+ [3]*(y*y) + [4]*(x*y)");
//   f2->SetParameters(4.6,1.8);
   TGraph2D *dte = new TGraph2D(nd,x,y,z);
 
   // Fill the 2D graph
   Double_t zmax = 0;
   for (Int_t i=0; i<nd; i++) {
     //if (z[i]>zmax) zmax = z[i];
      dte->SetPoint(i,x[i],y[i],z[i]);
      //ex = 0; //0.05*r.Rndm();
     // ey = 0; //0.05*r.Rndm();
    //  dte->SetPointError(i,ex,ey,ez[i]);
   }
 
   //f2->SetParameters(0.5,1.5);
   dte->Fit(f2);
   TF2 *fit2 = (TF2*)dte->FindObject("f2");
   fit2->SetTitle("CtB and CtW");
   gStyle->SetHistTopMargin(0);

   fit2->SetLineColor(1);
   fit2->SetLineWidth(1);
   c1->Modified();
   dte-> FitPanel();
   dte -> GetHistogram() ->GetXaxis()->SetTitle("CtB");
   dte -> GetHistogram() -> GetZaxis() -> SetLabelOffset(20.5);
   dte -> GetHistogram() ->GetYaxis()->SetTitle("CtW");
 f2 -> GetHistogram() -> GetZaxis() -> SetTitle("Cross-Section (pb)"); 
//   dte -> GetHistogram() -> GetZaxis() -> SetTitleOffset(0.5);
   dte -> SetMarkerStyle(20);
   fit2->Draw("surf1");
   dte->Draw("same p");
   c1->Update();
   c1->GetFrame()->SetBorderSize(12);
   c1->Modified();

   //   dte-> FitPanel();
   dte -> GetHistogram() ->GetXaxis()->SetTitle("CtB");
   dte -> GetHistogram() ->GetYaxis()->SetTitle("CtW");
   f2  -> GetZaxis() -> SetTitle("Cross-Section (pb)");
   f2 -> GetHistogram() -> GetZaxis() -> SetTitleOffset(0.0001);
//   c1->Update();
//   c1->GetFrame()->SetBorderSize(12);
//   c1->Modified();
}
