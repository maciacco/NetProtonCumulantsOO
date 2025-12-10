#include <TROOT.h>
#include <TCanvas.h>
#include <ROOT/RDataFrame.hxx>
#include <TLatex.h>
#include <TStyle.h>

void plot_cent(){
  gStyle->SetOptStat(0);
  ROOT::EnableImplicitMT(10);
  ROOT::RDataFrame df("DF_2423890592948768/O2minicolltable", "data/AO2D_LHC25ae_merged.root");
  auto h = df.Filter("std::abs(fZvtxMask) < 80 && !(fCentrality > 79)").Histo1D({"Centrality", ";FT0C Centrality (%);Entries", 10, 0, 100}, "fCentrality");
  h->SetLineWidth(2);
  h->SetLineColor(kBlue);
  h->GetYaxis()->SetRangeUser(0, 80000000);
  TCanvas c("c", "c", 600, 600);
  c.SetTopMargin(0.04);
  c.SetRightMargin(0.03);
  c.SetLeftMargin(0.14);
  c.cd();
  h->Draw();
  TLatex txt;
  txt.SetTextFont(45);
  txt.SetTextSize(25);
  txt.SetNDC();
  txt.DrawLatex(0.2, 0.88, "ALICE Work in Progress");
  txt.DrawLatex(0.2, 0.82, "OO #sqrt{#it{s}_{NN}} = 5.36 TeV");
  // txt.DrawLatex(0.2, 0.8, "#it{N}_{ev} = ");
  c.Print("cent.pdf");
}
