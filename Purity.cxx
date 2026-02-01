// TODO: study the purity of the selected sample

#include "utils.h"

Double_t GausDExpExp(Double_t *x, Double_t *par)
{
  Float_t xx =x[0];
  Double_t u = (xx - par[1]) / par[2];
  Double_t f = 0;
  if (u < par[3])
    f = TMath::Exp(-par[3] * (u - 0.5 * par[3]));
  else if (u <= par[4])
    f = TMath::Exp(-u * u * 0.5);
  else
    f = TMath::Exp(-par[4] * (u - 0.5 * par[4]));
  f = (par[0] * f) + TMath::Exp(-par[5] * xx + par[6]);
  return f;
}

Double_t GausDExp(Double_t *x, Double_t *par)
{
  Float_t xx =x[0];
  Double_t u = (xx - par[1]) / par[2];
  Double_t f = 0;
  if (u < par[3])
    f = TMath::Exp(-par[3] * (u - 0.5 * par[3]));
  else if (u <= par[4])
    f = TMath::Exp(-u * u * 0.5);
  else
    f = TMath::Exp(-par[4] * (u - 0.5 * par[4]));
  f = par[0] * f;
  return f;
}

void Purity(const char *inFile = /*"LHC25h3_567911_pid0_var_368"*/ "outfile", const char* outFile = "outPID_pid_data"){
  TFile *_file0 = TFile::Open(Form("%s/MB/%s.root", kResDir, inFile));
  TFile *fout = TFile::Open(Form("%s.root", outFile), "recreate");
  TH3D *outerPID[2]{nullptr};
  TH1D *purity[2]{nullptr};
  float ptBins[kNBinsPt + 1];
  for (int iB = 0; iB < kNBinsPt + 1; ++iB){
    ptBins[iB] = kMinPt + kDeltaPt * iB;
  }
  for (int iC{0}; iC < 2; ++iC){
    outerPID[iC] = (TH3D*)_file0->Get(Form("h%sOuterPID_0", kAntiMatterLabel[iC]));
    purity[iC] = new TH1D(Form("Purity_%s", kAntiMatterLabel[iC]), ";#it{p}_{T} (GeV/#it{c});S / (S + B)", kNBinsPt, ptBins);
    for (int iP{1}; iP <= kNBinsPt; ++iP){
      TH1D* outerPID_proj = (TH1D*)outerPID[iC]->ProjectionZ(Form("outerPID_%s_%.2f_%.2f", kAntiMatterLabel[iC], outerPID[iC]->GetYaxis()->GetBinLowEdge(iP), outerPID[iC]->GetYaxis()->GetBinUpEdge(iP)), 1, kNCentBins, iP, iP);

      TF1 *fit = nullptr;
      if (iP != 100) {
        TF1* fit_ = new TF1("fit_", GausDExp, -4., 4., 5);
        fit_->SetParLimits(0, 0., 1.e8);
        fit_->SetParLimits(1, -1.5, 1.5);
        fit_->SetParLimits(2, 0.4, 2.);
        fit_->SetParLimits(3, -3., -.8);
        fit_->SetParLimits(4, .8, 3.);

        outerPID_proj->Fit("fit_", "NMRL+", "", -1.5, 1.5);
        outerPID_proj->Fit("fit_", "NMRL+", "", -1.5, 1.5);

        fit = new TF1("fit", GausDExpExp, -4., 4., 7);
        fit->SetParameter(0, fit_->GetParameter(0));
        fit->SetParameter(1, fit_->GetParameter(1));
        fit->SetParameter(2, fit_->GetParameter(2));
        fit->SetParameter(3, fit_->GetParameter(3));
        fit->SetParameter(4, fit_->GetParameter(4));

        fit->SetParLimits(5, 0., 10.);
        fit->SetParLimits(6, -10., 10.);

//        outerPID_proj->Fit("fit", "MRL+", "", -2., 2.);
       outerPID_proj->Fit("fit", "MRL+", "", iP != 100 ? -4. : -4., 4.); // TODO: change upper to 4
       outerPID_proj->Fit("fit", "MRL+", "", iP != 100 ? -4. : -4., 4.);
//        outerPID_proj->Fit("fit", "MRL+", "", iP < 10 ? -3.1 : -3.9, 4.);
      }
      else {
        TF1 tmp("tmp", "gaus", -4., 4.);
        outerPID_proj->Fit("tmp", "MRL+", "", -1.5, 1.5);
        fit = new TF1("fit", "gaus(0) + expo(3)", -4., 4.);
        fit->SetParLimits(3, -10., 10.);
        fit->SetParLimits(4, -10., 10.);
        fit->SetParLimits(0, 1., 1.e7);
        fit->SetParLimits(1, -1., 1.);
        fit->SetParLimits(2, 0.5, 2.);
        outerPID_proj->Fit("fit", "MRL+", "", -4., 4.); // TODO: change upepr to 4
      }
      TF1 *sig = nullptr;
      if (iP != 100) sig = new TF1("sig", GausDExp, -4., 4., 5);
      else sig = new TF1("sig", "gaus", -4., 4.);
      TF1 *bkg = new TF1("bkg", "TMath::Exp(-[0]*x + [1])", -4., 4.);

      sig->SetParameter(0, fit->GetParameter(0));
      sig->SetParameter(1, fit->GetParameter(1));
      sig->SetParameter(2, fit->GetParameter(2));
      if (iP != 100) {
        sig->SetParameter(3, fit->GetParameter(3));
        sig->SetParameter(4, fit->GetParameter(4));
      }
      bkg->SetParameter(0, iP != 100 ? fit->GetParameter(5) : -fit->GetParameter(3));
      bkg->SetParameter(1, iP != 100 ? fit->GetParameter(6) : fit->GetParameter(4));
      double purity_ = (sig->Integral(-3., 3., 1.e-7)) / (sig->Integral(-3., 3., 1.e-7) + bkg->Integral(-3., 3., 1.e-7));
      purity[iC]->SetBinContent(iP, purity_);
      fout->cd();
      outerPID_proj->Write();
      bkg->Write();
      sig->Write();
      std::cout << "Purity = " << purity_ << std::endl;
    }
    fout->cd();
    purity[iC]->Write();
  }
  fout->Close();
}
