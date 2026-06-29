#include <TFile.h>
#include <TTree.h>
#include <TBranch.h>
#include <TH3F.h>
#include <TH1D.h>
#include <TH2D.h>
#include <TCanvas.h>
#include <TMath.h>
#include <Riostream.h>
#include "utils.h"
#include <TRandom3.h>
#include <TROOT.h>
#include <TNtupleD.h>
#include <TStopwatch.h>
#include <TClonesArray.h>
#include <vector>
#include <map>
#include <TGraphErrors.h>

const char* antimatt_str[]{"a", "m"};
const char* param_str[]{"m", "s"};

void ReadTree(const char* fname = "newTree_noTOF", const char* ofname = "LHC18pp_noTOF", const int iVarMin = 526, const int iVarMax = 527, const bool isMC = false, const bool isMCeff = false, const char source = kSources::kPrim)
{
  TFile* f_calib_pid[2];
  f_calib_pid[0] = TFile::Open("pid_dat.root");
  f_calib_pid[1] = TFile::Open("pid_mc.root");

  TGraphErrors* g_calib_pid[2][2];
  for (int i{0}; i < 2; ++i){
    for (int j{0}; j < 2; ++j)
      g_calib_pid[i][j] = static_cast<TGraphErrors*>(f_calib_pid[isMC]->Get(Form("calib_%s_%s", antimatt_str[i], param_str[j])));
  }

//  ROOT::EnableImplicitMT(10);

  TStopwatch w;
  w.Start();

  std::vector<int> var_vect;
  std::map<int, std::vector<int>> id_vect;
  for (int iV{iVarMin}; iV < iVarMax; ++iV) {
    for (int iV2{0}; iV2 < kNVar; ++iV2) {
      if (iV == kVar[iV2]) {
        var_vect.push_back(iV);

        int iTPCcls = (iV / kNTPCcls / kNChi2TPC / kNDCAxy / kNDCAz / kNITSPID) % kNTPCcls;
        int iChi2TPC = (iV / kNChi2TPC / kNDCAxy / kNDCAz / kNITSPID) % kNChi2TPC;
        int iDCAxy = (iV / kNDCAxy / kNDCAz / kNITSPID) % kNDCAxy;
        int iDCAz = (iV / kNDCAz / kNITSPID) % kNDCAz;
        int iITSPID = (iV / kNDCAz) % kNITSPID;
        int iTPCPID = (iV) % kNTPCPID;
        std::vector<int> ids({iTPCcls, iChi2TPC, iDCAxy, iDCAz, iITSPID, iTPCPID});
        id_vect.emplace(std::make_pair(iV, ids));
        std::cout << iTPCcls << "\t" << iChi2TPC << "\t" << iDCAxy << "\t" << iDCAz << "\t" << iITSPID << "\t" << iTPCPID << std::endl;
      }
    }
  }

  for (int v : var_vect) {
    std::cout << "var = " << v << std::endl;
  }

  int nSample = isMCeff ? 1 : kNSample; // TODO: change afte rMC closure
  const char* dir = kTriggerSel == 0x1 ? "MB" : "HM";

  TFile *fEffPr = isMCeff ? nullptr : TFile::Open(Form("%s/%s/%s_%d_%d.root", kResDir, dir, kEffPrFile, iVarMin, iVarMax)); // TODO: change after MC closure
  TFile f(Form("%s%s.root", /*kResDir*/ "/data/mciacco/NetP/PPrun3/"/* "/home/mciacco/NetProtonCumulantsOO/mixEv/results"*/, fname)); //  TODO: change back after run on mixed event

  const int nF = iVarMax - iVarMin;
  TFile ***o = new TFile**[nSample];
  for (int i{0}; i < nSample; ++i) {
    o[i] = new TFile*[nF];
  }
  for (int iS{0}; iS < nSample; ++iS){
    for (int iVar{iVarMin}; iVar < iVarMax; ++iVar){
      bool inVars = false;
      for (int iV{0}; iV < kNVar; ++iV) {
        if (iVar == kVar[iV]) {
          inVars = true;
        }
      }
      if (!inVars) continue;
      o[iS][iVar - iVarMin] = new TFile(Form("%s/%s/%s%d_var_%d.root", kResDir, dir, ofname, iS, iVar), "recreate");
    }
  }

  // track table (w/ MC info)
  float fPt = 0.f;
  int8_t fEtaMask = 0;
  int fSelMask = 0;
  float fOuterPID = 0.f;
  float fGenPt = -999.f;
  int8_t fGenEtaMask = 100;
  bool fIsReco = 0;
  int32_t fIndexMiniCollTables = 0;

  // collision table
  int64_t icoll = 0;
  char fZvtxMask = 0;
  uint8_t fTriggerMask = 0u;
  uint8_t fCentrality = 0u;
  uint8_t fCBMultiplicity = 0u;

  TTree *t = (TTree*)f.Get("newtree");

  TClonesArray *tracks = new TClonesArray("miniTrack");
  TClonesArray &tr = *tracks;
  t->SetBranchAddress("fZvtxMask", &fZvtxMask);
  t->SetBranchAddress("fTriggerMask", &fTriggerMask);
  t->SetBranchAddress("fNtracklets", &fCBMultiplicity);
  t->SetBranchAddress("fCentrality", &fCentrality);
  t->GetBranch("fTracks")->SetAutoDelete(kFALSE);
  t->SetBranchAddress("fTracks", &tracks);

  // Init histos and tuple
  TH1D **hCent = new TH1D*[nSample];
  TH1D **hNtrkl = new TH1D*[nSample];

  TH3D ***outerPID = new TH3D**[nSample];
  TNtupleD ***evtTuple = new TNtupleD**[nSample];
  TNtupleD ***evtTupleGen = new TNtupleD**[nSample];
  for (int i{0}; i < nSample; ++i) {
    outerPID[i] = new TH3D*[2];
    evtTuple[i] = new TNtupleD*[nF];
    evtTupleGen[i] = new TNtupleD*[nF];
  }

  TH1D ******hEffPr = new TH1D*****[2];
  for (int i{0}; i < 2; ++i) {
    hEffPr[i] = new TH1D****[kNCentBins];
    for (int j{0}; j < kNCentBins; ++j) {
      hEffPr[i][j] = new TH1D***[kNEtaBins];
      for (int k{0}; k < kNEtaBins; ++k) {
        hEffPr[i][j][k] = new TH1D**[nSample];
        for (int l{0}; l < nSample; ++l) {
          hEffPr[i][j][k][l] = new TH1D*[nF];
        }
      }
    }
  }

  TH1D ******hEffPrTrkl = new TH1D*****[2];
  for (int i{0}; i < 2; ++i) {
    hEffPrTrkl[i] = new TH1D****[kNTrklBins];
    for (int j{0}; j < kNTrklBins; ++j) {
      hEffPrTrkl[i][j] = new TH1D***[kNEtaBins];
      for (int k{0}; k < kNEtaBins; ++k) {
        hEffPrTrkl[i][j][k] = new TH1D**[nSample];
        for (int l{0}; l < nSample; ++l) {
          hEffPrTrkl[i][j][k][l] = new TH1D*[nF];
        }
      }
    }
  }

  for (int iS = 0; iS < nSample; ++iS){
    hCent[iS] = new TH1D(Form("hCent_%d", iS), ";Centrality (%);Entries", kNCentBinsSmall, kCentBinsSmall);
    hNtrkl[iS] = new TH1D(Form("hNtrkl_%d", iS), ";#it{N}_{tracklets}^{0.7 < |#eta| < 1.2};Entries", kNTrklBinsSmall, kTrklBinsSmall);

    for (int iVar{iVarMin}; iVar < iVarMax; ++iVar)
    {

      bool inVars = false;
      for (int iV{0}; iV < kNVar; ++iV) {
        if (iVar == kVar[iV]) {
          inVars = true;
        }
      }
      if (!inVars) continue;
      evtTuple[iS][iVar - iVarMin] = new TNtupleD(Form("evtTuple_%d", iVar), Form("evtTuple_%d", iVar), "cent:q1pP:q1pN:q2pP:q2pN:q3pP:q3pN:q4pP:q4pN:q5pP:q5pN:q6pP:q6pN:ntrkl");
      evtTuple[iS][iVar - iVarMin]->SetDirectory(o[iS][iVar - iVarMin]);
      for (int iC = 0; iC < 2; ++iC){
        if (isMC) {
          evtTupleGen[iS][iVar - iVarMin] = new TNtupleD(Form("evtTupleGen_%d", iVar), Form("evtTupleGen_%d", iVar), "cent:q1pP:q1pN:ntrkl");
          evtTupleGen[iS][iVar - iVarMin]->SetDirectory(o[iS][iVar - iVarMin]);
        }
        for (int iEta = 0; iEta < kNEtaBins; ++iEta){
          if (fEffPr){
            for (int iCent = 0; iCent < kNCentBins; ++iCent){
              hEffPr[iC][iCent][iEta][iS][iVar - iVarMin] = (TH1D*)fEffPr->Get(Form("subsample_%d_var_%d/h%sEff%s_%d_%d_%d", 1, iVar, kAntiMatterLabel[iC], kPartLabel[0], iCent, iEta, iVar));
            }
            for (int iTrkl = 0; iTrkl < kNTrklBins; ++iTrkl){
              hEffPrTrkl[iC][iTrkl][iEta][iS][iVar - iVarMin] = (TH1D*)fEffPr->Get(Form("subsample_%d_var_%d/h%sEffTrkl%s_%d_%d_%d", 1, iVar, kAntiMatterLabel[iC], kPartLabel[0], iTrkl, iEta, iVar));
            }
          }
        }
      }
    }
  }

  // histos
  double etaBins[kNEtaBins + 1];
  for (int iB = 0; iB < kNEtaBins + 1; ++iB){
    etaBins[iB] = kMinEta + kDeltaEta * iB;
  }
  double ptBins[kNBinsPt + 1];
  for (int iB = 0; iB < kNBinsPt + 1; ++iB){
    ptBins[iB] = kMinPt + kDeltaPt * iB;
  }
  std::cout << kNBinsPt << std::endl;
  double pidBins[kNBinsPID + 1];
  for (int iB = 0; iB < kNBinsPID + 1; ++iB){
    pidBins[iB] = kMinPID + kDeltaPID * iB;
  }
  for (int iS = 0; iS < nSample; ++iS){
    for (int iC = 0; iC < 2; ++iC){
      outerPID[iS][iC] = new TH3D(Form("h%sOuterPID_%d", kAntiMatterLabel[iC], iS), ";Centrality (%);#it{p}_{T} (GeV/#it{c});n#sigma (a.u.)", kNCentBins, kCentBins, kNBinsPt, ptBins, kNBinsPID, pidBins);
    }
  }

  TH3F **hGenRecProton[2];
  TH3D **hGenProton[2];
  TH3D **hRecProton[2];
  TH3D **hGenProtonTrkl[2];
  TH3D **hRecProtonTrkl[2];

  for (int i{0}; i < 2; ++i){
    hGenRecProton[i] = new TH3F*[nF];
    hGenProton[i] = new TH3D*[nF];
    hRecProton[i] = new TH3D*[nF];
    hGenProtonTrkl[i] = new TH3D*[nF];
    hRecProtonTrkl[i] = new TH3D*[nF];
  }

  //if (isMC) {
    for (int iV{iVarMin}; iV < iVarMax; ++iV){
      for (int iC = 0; iC < 2; ++iC){
        hRecProton[iC][iV - iVarMin] = new TH3D(Form("h%sRecProton_%d", kAntiMatterLabel[iC], iV), ";Centrality (%);#it{p}_{T} (GeV/#it{c});#eta", kNCentBins, kCentBins, kNBinsPt, ptBins, kNEtaBins, etaBins);
        hRecProtonTrkl[iC][iV - iVarMin] = new TH3D(Form("h%sRecProtonTrkl_%d", kAntiMatterLabel[iC], iV), ";#it{N}_{trkl};#it{p}_{T} (GeV/#it{c});#eta", kNTrklBins, kTrklBins, kNBinsPt, ptBins, kNEtaBins, etaBins);
        if (isMC) {
          hGenProton[iC][iV - iVarMin] = new TH3D(Form("h%sGenProton_%d", kAntiMatterLabel[iC], iV), ";Centrality (%);#it{p}_{T} (GeV/#it{c});#eta", kNCentBins, kCentBins, kNBinsPt, ptBins, kNEtaBins, etaBins);
          hGenProtonTrkl[iC][iV - iVarMin] = new TH3D(Form("h%sGenProtonTrkl_%d", kAntiMatterLabel[iC], iV), ";#it{N}_{trkl};#it{p}_{T} (GeV/#it{c});#eta", kNTrklBins, kTrklBins, kNBinsPt, ptBins, kNEtaBins, etaBins);
          hGenRecProton[iC][iV - iVarMin] = new TH3F(Form("h%sGenRecProton_%d", kAntiMatterLabel[iC], iV), ";Centrality (%);#it{N}_{gen};#it{N_rec}", kNCentBins, 0, 100, 200, 0, 200, 200, 0, 200);
        }
      }
    }
  //}

  // loop variables
  Long64_t nEntries = kLimitSample ? kLimitedSample : t->GetEntries();
  TH1D hCentTmp("hCentTmp", "hCentTmp", kNCentBins, kCentBins);
  TH1D hCentSmallTmp("hCentSmallTmp", "hCentSmallTmp", kNCentBinsSmallTmp, kCentBinsSmallTmp);
  TH1D hEtaTmp("hEtaTmp", "hEtaTmp", kNEtaBins, etaBins);
  TH1D hPtTmp("hPtTmp", "hPtTmp", kNBinsPt, ptBins);

  // Event loop
  // variables to fill in loop
  double qPr_1_gen_tmp[] = {0, 0};
  Long64_t nPr_gen[] = {0, 0};

  double qPr_1_tmp[2] = {0, 0};
  double qPr_2_tmp[2] = {0, 0};
  double qPr_3_tmp[2] = {0, 0};
  double qPr_4_tmp[2] = {0, 0};
  double qPr_5_tmp[2] = {0, 0};
  double qPr_6_tmp[2] = {0, 0};
  Long64_t nPr[] = {0, 0};

  gRandom->SetSeed(42);
  Long64_t ievStart = 0; // isMC ? 0 : 400000000;
  for (Long64_t i = ievStart; i < nEntries; ++i){
    // temporary cut on bad run
    const int iS = (int)(gRandom->Rndm() * nSample);

    Long64_t e = i;
    if (!(i%1000000)) std::cout << "n_ev = " << i << "\t" << (int)fCentrality<< std::endl;

    Long64_t tentry = t->LoadTree(e);
    t->GetEntry(tentry);

//    if (static_cast<int>(fCBMultiplicity < 6)) continue; // only for checks on secondary population of events

    if (static_cast<int>(fCentrality) > 100) continue;
    double cent = hCentSmallTmp.GetBinCenter(static_cast<int>(fCentrality) + .1);
    // std::cout << cent << std::endl;
    if (cent > kMaxCent || cent < kMinCent) continue;

     // std::cout << (int)fCentrality << "\t" << cent << std::endl;

/*    if ((fTriggerMask & 0x2) == 0x2) { // high granularity
      cent = cent / 100.f;
    }
*/
//    if (!((fTriggerMask & kTriggerSel) == kTriggerSel) && !isMC) {
//      continue;x
//    }

    int ic = hCentTmp.FindBin(cent + 0.005f);
    int ic_sm = hCentSmallTmp.FindBin(cent + 0.005f);
    if (std::abs(fZvtxMask) > kZvtxCut[2] || std::abs(fZvtxMask) < kZvtxCutMin) continue; // TODO: uncomment for usual runs

    hCent[iS]->Fill(cent);
    hNtrkl[iS]->Fill(fCBMultiplicity);

    for (int const& iVar : var_vect)
    {
      bool inVars = false;

      qPr_1_gen_tmp[0] = 0, qPr_1_gen_tmp[1] = 0;
      nPr_gen[0] = 0, nPr_gen[1] = 0;
      qPr_1_tmp[0] = 0, qPr_1_tmp[1] = 0;
      qPr_2_tmp[0] = 0, qPr_2_tmp[1] = 0;
      qPr_3_tmp[0] = 0, qPr_3_tmp[1] = 0;
      qPr_4_tmp[0] = 0, qPr_4_tmp[1] = 0;
      qPr_5_tmp[0] = 0, qPr_5_tmp[1] = 0;
      qPr_6_tmp[0] = 0, qPr_6_tmp[1] = 0;
      nPr[0] = 0, nPr[1] = 0;

// std::cout << "zvts cut --> " << static_cast<int>(kZvtxCut[id_vect[iVar][5]]) << std::endl;
      // variation on z vtx

      if (std::abs(fZvtxMask) > kZvtxCut[id_vect[iVar][5]]) continue; // TODO: uncomment for usual runs

      // std::cout << "Ntracks = " << tracks->GetEntries() << std::endl;
      for (int itrk = 0; itrk < tracks->GetEntries(); ++itrk) {

        miniTrack* trk_tmp = (miniTrack*)tracks->At(itrk);

        if (isMC) {
          if ( std::abs(trk_tmp->fGenPt) < kTOFptCut + 0.1f && std::abs(trk_tmp->fGenPt) > kPtLowLimitPr &&
               trk_tmp->fGenEtaMask < kEtaCut && trk_tmp->fGenEtaMask > -kEtaCut )
          {
            float eta_MC = static_cast<float>(trk_tmp->fGenEtaMask) / 100.f;
            int ie_MC = hEtaTmp.FindBin(eta_MC);
            int im_MC = trk_tmp->fGenPt > 0 ? 1 : 0;
// TODO: removed only for theFIST run. to be re-added for full run using anchored MC
            if (((trk_tmp->fSelMask & BIT(20)) != BIT(20)) && (source == kSources::kWD)) continue;
            if (((trk_tmp->fSelMask & BIT(22)) != BIT(22)) && (source == kSources::kPrim)) continue;
            hGenProton[im_MC][iVar - iVarMin]->Fill(cent, std::abs(trk_tmp->fGenPt), eta_MC);
            hGenProtonTrkl[im_MC][iVar - iVarMin]->Fill(fCBMultiplicity, std::abs(trk_tmp->fGenPt), eta_MC);
            if ( std::abs(trk_tmp->fGenPt) < kTOFptCut && std::abs(trk_tmp->fGenPt) > kPtLowLimitPr ) {
//               std::cout << im_MC << std::endl;
              qPr_1_gen_tmp[im_MC] += 1.;
              nPr_gen[im_MC] += 1;
            }
          } else {
            continue;
          }
        }
//        int im = trk_tmp->fPt > 0 ? 1 : 0;
//        int pt_bin = hPtTmp.FindBin(std::abs(trk_tmp->fPt));
//        std::cout << "im = " << im << ", pt_bin = " << pt_bin << ", pt = " << trk_tmp->fPt << ", calib[0]" << g_calib_pid[im][0]->GetPointY(pt_bin - 1) << std::endl;
//        std::cout << "pid cut --> "<< kOuterPIDcut[id_vect[iVar][4]] << std::endl;
        if (!(
            std::abs(trk_tmp->fPt) > kPtLowLimitPr && std::abs(trk_tmp->fPt) < kTOFptCut &&
// ONLY FOR NEGATIVE TRACKS!!! TODO: REMOV EFOR USUAL RUNS
//            trk_tmp->fPt < 0 &&
            (trk_tmp->fEtaMask < kEtaCut && trk_tmp->fEtaMask > -kEtaCut) &&
            (trk_tmp->fEtaMask < -kEtaCutMin || trk_tmp->fEtaMask > kEtaCutMin)
              &&
// UNCOMMENT IF NOT USING RECENTERING OF PID
              (std::abs(trk_tmp->fOuterPID) < kOuterPIDcut[id_vect[iVar][4]])

//            (std::abs((trk_tmp->fOuterPID - g_calib_pid[im][0]->GetPointY(pt_bin - 1)) / g_calib_pid[im][1]->GetPointY(pt_bin - 1)) < kOuterPIDcut[id_vect[iVar][4]])
            )
        ) continue;
        if (

            ( ( (((trk_tmp->fSelMask & kCutTPCcls[id_vect[iVar][0]]) == kCutTPCcls[id_vect[iVar][0]]) || ((trk_tmp->fSelMask & kCutTPCcls2[id_vect[iVar][0]]) == kCutTPCcls2[id_vect[iVar][0]]) ) && kRequireTPCclsCut[id_vect[iVar][0]] ) || !kRequireTPCclsCut[id_vect[iVar][0]] ) &&
            ( ( (((trk_tmp->fSelMask & kCutChi2TPC[id_vect[iVar][1]]) == kCutChi2TPC[id_vect[iVar][1]]) || ((trk_tmp->fSelMask & kCutChi2TPC2[id_vect[iVar][1]]) == kCutChi2TPC2[id_vect[iVar][1]]) ) && kRequireChi2TPCCut[id_vect[iVar][1]] ) || !kRequireChi2TPCCut[id_vect[iVar][1]] ) &&
            ( ( ((trk_tmp->fSelMask & kCutDCAxy[id_vect[iVar][2]]) == kCutDCAxy[id_vect[iVar][2]] || (trk_tmp->fSelMask & kCutDCAxy2[id_vect[iVar][2]]) == kCutDCAxy2[id_vect[iVar][2]]) && kRequireDCAxyCut[id_vect[iVar][2]] ) || !kRequireDCAxyCut[id_vect[iVar][2]] ) &&
            ( ( ((trk_tmp->fSelMask & kCutDCAz[id_vect[iVar][3]]) == kCutDCAz[id_vect[iVar][3]] || (trk_tmp->fSelMask & kCutDCAz2[id_vect[iVar][3]]) == kCutDCAz2[id_vect[iVar][3]]) && kRequireDCAzCut[id_vect[iVar][3]] ) || !kRequireDCAzCut[id_vect[iVar][3]] )

//            ( ( ((trk_tmp->fSelMask & kCutITSPID[iITSPID]) == kCutITSPID[iITSPID] || (trk_tmp->fSelMask & kCutITSPID2[iITSPID]) == kCutITSPID2[iITSPID]) && kRequireDCAzCut[iITSPID] ) || !kRequireITSPIDCut[iITSPID] ) &&
            //( ( ((trk_tmp->fSelMask & kCutTPCPID[iTPCPID]) == kCutDCAz[iTPCPID] || (trk_tmp->fSelMask & kCutTPCPID2[iTPCPID]) == kCutTPCPID2[iTPCPID]) && kRequireTPCPIDCut[iTPCPID] ) || !kRequireTPCPIDCut[iTPCPID] ) &&
          )
        {
          if (isMC) {
            if (!trk_tmp->fIsReco || trk_tmp->fGenPt < -998.f) continue;
          }
// UNCOMMENT IF NOT USING RECENTERING OF PID
          int im = trk_tmp->fPt > 0 ? 1 : 0;
          float eta_ = static_cast<float>(trk_tmp->fEtaMask) / 100.f;
          int ie = hEtaTmp.FindBin(eta_);

         // std::cout << im << "\t" << ic - 1 << "\t" << ie - 1 << "\t" << iVar - iVarMin << std::endl;
          double eff = fEffPr ? hEffPr[im][ic - 1][ie - 1][iS][iVar - iVarMin]->GetBinContent(hEffPr[im][ic - 1][ie - 1][iS][iVar - iVarMin]->FindBin(std::abs(trk_tmp->fPt))) : kDummyEffPr;
          if (fEffPr && eff < 1.e-12) continue;
//          if (im > 0.5 && !isMC && std::abs(trk_tmp->fPt) >= 1.f) {eff *= 0.97;} // test systematic effect on k1: TODO: remove for final results

          // CHECK TRACKING UNCERTAINTY
//          eff *= 0.98;

// im == 1 ? im =  0 : im = 1; // TODO: remove for standard analysis: used only for pos mixing
          hRecProton[im][iVar - iVarMin]->Fill(cent, std::abs(trk_tmp->fPt), eta_, 1./eff);
          hRecProtonTrkl[im][iVar - iVarMin]->Fill(fCBMultiplicity, std::abs(trk_tmp->fPt), eta_, 1./eff);
          qPr_1_tmp[im] += (1. / eff);
          qPr_2_tmp[im] += (1. / powI(eff, 2));
          qPr_3_tmp[im] += (1. / powI(eff, 3));
          qPr_4_tmp[im] += (1. / powI(eff, 4));
          qPr_5_tmp[im] += (1. / powI(eff, 5));
          qPr_6_tmp[im] += (1. / powI(eff, 6));
          nPr[im] += 1;

          // histos
          outerPID[iS][im]->Fill(cent, std::abs(trk_tmp->fPt), trk_tmp->fOuterPID);
        }
      }
      if (isMC) {
        for (int iM = 0; iM < 2; ++iM){
          //hGenRecProton[iM][iVar - iVarMin]->Fill(cent, nPr_gen[iM], nPr[iM]);
          hGenRecProton[iM][iVar - iVarMin]->Fill(cent, nPr_gen[iM], nPr[iM]);
          evtTupleGen[iS][iVar - iVarMin]->Fill(cent, qPr_1_gen_tmp[1], qPr_1_gen_tmp[0], fCBMultiplicity);
        }
      }

      evtTuple[iS][iVar - iVarMin]->Fill(cent, qPr_1_tmp[1], qPr_1_tmp[0], qPr_2_tmp[1], qPr_2_tmp[0], qPr_3_tmp[1], qPr_3_tmp[0], qPr_4_tmp[1], qPr_4_tmp[0], qPr_5_tmp[1], qPr_5_tmp[0], qPr_6_tmp[1], qPr_6_tmp[0], fCBMultiplicity);
    }
  }

  // Process output
  for (int iVar{iVarMin}; iVar < iVarMax; ++iVar)
  {
    bool inVars = false;
    for (int iV{0}; iV < kNVar; ++iV) {
      if (iVar == kVar[iV]) {
        inVars = true;
      }
    }
    if (!inVars) continue;

    for (int iS{0}; iS < nSample; ++iS){
      //if (isMC) {
        o[iS][iVar - iVarMin]->cd();
        for (int iM = 0; iM < 2; ++iM){
          if (isMC) {
            hGenProton[iM][iVar - iVarMin]->Write();
            hGenProtonTrkl[iM][iVar - iVarMin]->Write();
          }
          hRecProton[iM][iVar - iVarMin]->Write();
          hRecProtonTrkl[iM][iVar - iVarMin]->Write();
          if (isMC) hGenRecProton[iM][iVar - iVarMin]->Write();
        }
        if (isMC) evtTupleGen[iS][iVar - iVarMin]->Write();
      //}

      o[iS][iVar - iVarMin]->cd();
      hCent[iS]->Write();
      hNtrkl[iS]->Write();
      for (int iC{0}; iC < 2; ++iC){
        outerPID[iS][iC]->Write();
      }
      evtTuple[iS][iVar - iVarMin]->Write();
    }
  }

  for (int iVar{iVarMin}; iVar < iVarMax; ++iVar){
    bool inVars = false;
    for (int iV{0}; iV < kNVar; ++iV) {
      if (iVar == kVar[iV]) {
        inVars = true;
      }
    }
    if (!inVars) continue;
    for (int iS{0}; iS < nSample; ++iS){
      o[iS][iVar - iVarMin]->Close();
    }
  }

  w.Stop();
  w.Print();

  f.Close();
}
