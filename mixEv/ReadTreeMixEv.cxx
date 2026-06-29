// TODO: change back the mismatch between Gen and Reco (done for thefist)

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
#include <TGraph.h>

#include <deque>

#ifdef __CINT__
#pragma link C++ class std::vector<miniTrack>+;
#pragma link C++ class std::deque<miniEvent>+;
#endif

void ReadTreeMixEv(const char* fname = "newTree_noTOF", const char* ofname = "LHC18pp_noTOF", const int iVarMin = 526, const int iVarMax = 527, const bool isMC = false, const char source = kSources::kPrim)
{
  std::cout << fname << ", "<< isMC << std::endl;

  std::array<std::vector<double>, kNCentBins> kMultBinsMix;

// PP
  kMultBinsMix[0] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 7, 2000});
  kMultBinsMix[1] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 2000});
  kMultBinsMix[2] = std::vector<double>({0, 1, 2, 3, 4, 5, 2000});
  kMultBinsMix[3] = std::vector<double>({0, 1, 2, 3, 4, 5, 2000});
  kMultBinsMix[4] = std::vector<double>({0, 1, 2, 3, 4, 2000});
  kMultBinsMix[5] = std::vector<double>({0, 1, 2, 3, 4, 2000});
  kMultBinsMix[6] = std::vector<double>({0, 1, 2, 3, 2000});
  kMultBinsMix[7] = std::vector<double>({0, 1, 2, 3, 2000});
  kMultBinsMix[8] = std::vector<double>({0, 1, 2, 3, 2000});
  kMultBinsMix[9] = std::vector<double>({0, 1, 2, 3, 2000});


// POS TRACKS
/*  kMultBinsMix[0] = std::vector<double>({0, 18, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 35, 37, 40, 200});
  kMultBinsMix[1] = std::vector<double>({0, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 28, 30, 200});
  kMultBinsMix[2] = std::vector<double>({0, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 21, 22, 24, 200});
  kMultBinsMix[3] = std::vector<double>({0, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18, 20, 200});
  kMultBinsMix[4] = std::vector<double>({0, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 200});
  kMultBinsMix[5] = std::vector<double>({0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 200});
  kMultBinsMix[6] = std::vector<double>({0, 2, 3, 4, 5, 6, 7, 8, 9, 10, 200});
  kMultBinsMix[7] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 7, 8, 200});
  kMultBinsMix[8] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 7, 8, 200});
*/


// NEG TRACKS
/*
  kMultBinsMix[0] = std::vector<double>({0, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 44, 45, 48, 200});
  kMultBinsMix[1] = std::vector<double>({0, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 36, 200});
  kMultBinsMix[2] = std::vector<double>({0, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 29, 200});
  kMultBinsMix[3] = std::vector<double>({0, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 24, 200});
  kMultBinsMix[4] = std::vector<double>({0, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 20, 200});
  kMultBinsMix[5] = std::vector<double>({0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 200});
  kMultBinsMix[6] = std::vector<double>({0, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 200});
  kMultBinsMix[7] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 200});
  kMultBinsMix[8] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 7, 8, 200});
*/

/*
  kMultBinsMix[0] = std::vector<double>({0, 17, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 35, 38, 200});
  kMultBinsMix[1] = std::vector<double>({0, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 29, 200});
  kMultBinsMix[2] = std::vector<double>({0, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 20, 21, 23, 200});
  kMultBinsMix[3] = std::vector<double>({0, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 19, 200});
  kMultBinsMix[4] = std::vector<double>({0, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 200});
  kMultBinsMix[5] = std::vector<double>({0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 200});
  kMultBinsMix[6] = std::vector<double>({0, 2, 3, 4, 5, 6, 7, 8, 10, 200});
  kMultBinsMix[7] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 7, 8, 200});
*/

/*
  kMultBinsMix[0] = std::vector<double>({0, 17, 20, 22, 23, 25, 27, 29, 31, 35, 2000});
  kMultBinsMix[1] = std::vector<double>({0, 12, 14, 16, 17, 19, 20, 22, 23, 26, 2000});
  kMultBinsMix[2] = std::vector<double>({0, 9, 10, 12, 13, 14, 15, 17, 18, 21, 2000});
  kMultBinsMix[3] = std::vector<double>({0, 6, 8, 9, 10, 11, 12, 13, 15, 17, 2000});
  kMultBinsMix[4] = std::vector<double>({0, 4, 6, 7, 8, 9, 10, 11, 13, 2000});
  kMultBinsMix[5] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 2000});
  kMultBinsMix[6] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 7, 2000});
  kMultBinsMix[7] = std::vector<double>({0, 1, 2, 3, 4, 5, 7, 2000});
*/

// DATA OO
/*  kMultBinsMix[0] = std::vector<double>({0, 17, 20, 22, 24, 26, 27, 29, 32, 36, 2000});
  kMultBinsMix[1] = std::vector<double>({0, 12, 14, 16, 17, 19, 20, 22, 24, 27, 2000});
  kMultBinsMix[2] = std::vector<double>({0, 9, 11, 12, 13, 14, 16, 17, 19, 21, 2000});
  kMultBinsMix[3] = std::vector<double>({0, 6, 8, 9, 10, 11, 12, 13, 15, 17, 2000});
  kMultBinsMix[4] = std::vector<double>({0, 2, 4, 6, 7, 8, 9, 10, 12, 14, 2000});
  kMultBinsMix[5] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 2000});
  kMultBinsMix[6] = std::vector<double>({0, 1, 2, 3, 4, 5, 6, 7, 8, 2000});
  kMultBinsMix[7] = std::vector<double>({0, 1, 2, 3, 4, 5, 7, 2000});
*/


/*  kMultBinsMix[0] = std::vector<double>({0, 58, 62, 64, 67, 69, 71, 74, 77, 81, 2000});
  kMultBinsMix[1] = std::vector<double>({0, 41, 45, 47, 49, 51, 53, 55, 57, 61, 2000});
  kMultBinsMix[2] = std::vector<double>({0, 31, 33, 35, 37, 39, 41, 42, 45, 48, 2000});
  kMultBinsMix[3] = std::vector<double>({0, 23, 25, 27, 28, 30, 31, 33, 35, 37, 2000});
  kMultBinsMix[4] = std::vector<double>({0, 17, 19, 20, 21, 23, 24, 25, 27, 29, 2000});
  kMultBinsMix[5] = std::vector<double>({0, 12, 14, 15, 16, 17, 18, 19, 21, 23, 2000});
  kMultBinsMix[6] = std::vector<double>({0, 8, 10, 11, 12, 13, 14, 15, 16, 18, 2000});
  kMultBinsMix[7] = std::vector<double>({0, 6, 7, 8, 9, 10, 11, 12, 13, 2000});
*/

/*
  kMultBinsMix[0] = std::vector<double>({0, 28, 30, 32, 33, 35, 36, 38, 40, 42, 2000});
  kMultBinsMix[1] = std::vector<double>({0, 20, 22, 23, 25, 26, 27, 28, 30, 32, 2000});
  kMultBinsMix[2] = std::vector<double>({0, 15, 16, 18, 19, 20, 21, 22, 24, 26, 2000});
  kMultBinsMix[3] = std::vector<double>({0, 11, 12, 13, 14, 15, 16, 17, 19, 20, 2000});
  kMultBinsMix[4] = std::vector<double>({0, 8, 9, 10, 11, 12, 13, 15, 16, 2000});
  kMultBinsMix[5] = std::vector<double>({0, 6, 7, 8, 9, 10, 11, 13, 2000});
  kMultBinsMix[6] = std::vector<double>({0, 4, 5, 6, 7, 8, 9, 10, 2000});
  kMultBinsMix[7] = std::vector<double>({0, 3, 4, 5, 6, 7, 8, 2000});
*/

// SIM THEFIST
/*  kMultBinsMix[0] = std::vector<double>({0, 16, 18, 19, 20, 21, 22, 24, 25, 27, 2000});
  kMultBinsMix[1] = std::vector<double>({0, 11, 13, 14, 15, 16, 17, 18, 19, 21, 2000});
  kMultBinsMix[2] = std::vector<double>({0, 8, 10, 11, 12, 13, 14, 15, 17, 2000});
  kMultBinsMix[3] = std::vector<double>({0, 6, 7, 8, 9, 10, 11, 12, 14, 2000});
  kMultBinsMix[4] = std::vector<double>({0, 4, 5, 6, 7, 8, 9, 10, 11, 2000});
  kMultBinsMix[5] = std::vector<double>({0, 3, 4, 5, 6, 7, 8, 9, 2000});
  kMultBinsMix[6] = std::vector<double>({0, 2, 3, 4, 5, 6, 7, 2000});
  kMultBinsMix[7] = std::vector<double>({0, 2, 3, 4, 5, 6, 2000});
*/

  

  TStopwatch w;
  w.Start();

  const char* dir = kTriggerSel == 0x1 ? "MB" : "HM";

  TFile f(Form("%s/%s.root", kDataDir /*"/home/mciacco/NetProtonCumulantsOO/results/ft0m_neg"*/ /*"/mnt/temp/restore-data/data/mciacco/NetP/downloadsSmall"*/, fname)); // TODO: change dir for mixing in real data
  TFile fo(Form("%s/%s.root", kResDir, ofname), "recreate");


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
  uint8_t fNtracklets = 0u;
  uint8_t fV0Multiplicity = 0u;
  uint8_t fNtracks = 0u;

  TTree *t = (TTree*)f.Get("newtree");

  TClonesArray *tracks = new TClonesArray("miniTrack");
  TClonesArray &tr = *tracks;
  t->SetBranchAddress("fZvtxMask", &fZvtxMask);
  t->SetBranchAddress("fTriggerMask", &fTriggerMask);
  t->SetBranchAddress("fNtracklets", &fNtracklets);
  t->SetBranchAddress("fCentrality", &fV0Multiplicity);
  t->SetBranchAddress("fNtracks", &fNtracks);
  t->GetBranch("fTracks")->SetAutoDelete(kFALSE);
  t->SetBranchAddress("fTracks", &tracks);


  // track table (w/ MC info)
  float _fPt = 0.f;
  int8_t _fEtaMask = 0;
  int _fSelMask = 0;
  float _fOuterPID = 0.f;
  float _fGenPt = -999.f;
  int8_t _fGenEtaMask = 100;
  bool _fIsReco = 0;
  int32_t _fIndexMiniCollTables = 0;

  // collision table
  int64_t _icoll = 0;
  char _fZvtxMask = 0;
  uint8_t _fTriggerMask = 0u;
  uint8_t _fNtracklets = 0u;
  uint8_t _fV0Multiplicity = 0u;
  uint8_t _fNtracks = 0u;

  TTree *_t = new TTree("newtree", "newtree");

  TClonesArray *_tracks = new TClonesArray("miniTrack");
  _t->Branch("fZvtxMask", &_fZvtxMask);
  _t->Branch("fTriggerMask", &_fTriggerMask);
  _t->Branch("fNtracklets", &_fNtracklets);
  _t->Branch("fCentrality", &_fV0Multiplicity);
  _t->Branch("fNtracks", &_fNtracks);
  _t->Branch("fTracks", &_tracks);


  // histos
  double vtxBins[kNVtxBins + 1];
  for (int iB = 0; iB < kNVtxBins + 1; ++iB){
    vtxBins[iB] = kMinVtx + kDeltaVtx * iB;
  }

  // loop variables
  Long64_t nEntries = kLimitSample ? kLimitedSample : t->GetEntries();
  TH1D hCentTmp("hCentTmp", "hCentTmp", kNCentBins, kCentBins);
  TH1D hTrklTmp("hTrklTmp", "hTrklTmp", kNTrklBins, kTrklBins);
  TH1D hCentMidTmp("hCentMidTmp", "hCentMidTmp", kNCentBinsMidTmp, kCentBinsMidTmp);
  TH1D hCentSmallTmp("hCentSmallTmp", "hCentSmallTmp", kNCentBinsSmallTmp, kCentBinsSmallTmp);
  TH1D hVtxTmp("hVtxTmp", "hVtxTmp", kNVtxBins, vtxBins);
  TH1D* hMultTmp[kNCentBins];
  for (int iCB{0}; iCB < kNCentBins; ++iCB){
    hMultTmp[iCB] = new TH1D(Form("hMultTmp_%d", iCB), ";Mult;Entries", int(kMultBinsMix[iCB].size()) - 1, kMultBinsMix[iCB].data());
  }

  std::deque<miniEvent> evq;
  int iQ{0};

//  TFile fcut("../out_file_cut.root");
//  TGraph* gcut = (TGraph*)fcut.Get("cut_cent");

  auto selEv = [&](int e){
    Long64_t tentry = t->LoadTree(e);
    t->GetEntry(tentry);

    if (static_cast<int>(fV0Multiplicity) > 100 || static_cast<int>(fV0Multiplicity) < 0) return false;
    double cent = hCentSmallTmp.GetBinCenter(static_cast<int>(fV0Multiplicity) + .1);
    if (cent > kMaxCent || cent < kMinCent) return false;

    if (std::abs(fZvtxMask) > kZvtxCut || std::abs(fZvtxMask) < kZvtxCutMin) return false;

//    double cut = gcut->GetPointY(hCentSmallTmp.FindBin(cent) - 1);
//    if (static_cast<int>(fNtracks) < cut) return false;

    return true;
  };

  // Event loop
  gRandom->SetSeed(42);
  Long64_t ievStart = 0; // isMC ? 0 : 400000000;
  Long64_t jev{ievStart};
  for (Long64_t i = ievStart; i < nEntries; ++i){
//    std::cout << "n_ev = " << i << ", jev = " << jev << std::endl;

    // fill the deque here
    while ((evq.size() <= maxDequeSize) && (jev < nEntries)) {
      if (!selEv(jev++)) continue;
      miniEvent ev_tmp(fZvtxMask, fTriggerMask, fNtracklets, fV0Multiplicity, fNtracks, tracks);
      evq.emplace_back(ev_tmp);
    }

    if (evq.empty() || (jev >= nEntries)) break;

    double cent = hCentSmallTmp.GetBinCenter(static_cast<int>(evq.front().fV0Multiplicity) + .1);

    int ic = hCentTmp.FindBin(cent + 0.005f); // -> to be taken from the front of the deque
    int ic_sm = hCentSmallTmp.FindBin(cent + 0.005f);

    // loop on the deque and generate the mixed event
    long unsigned int ievSamp{0};
    int inspectedEvents{0};
    int ntr = evq.front().fTracks.size();
    bool stopMix =  (jev >= (nEntries));
    miniEvent evMxd(evq.front().fZvtxMask, evq.front().fTriggerMask, evq.front().fNtracklets, evq.front().fV0Multiplicity, evq.front().fNtracks);
    evq.pop_front();
    while (inspectedEvents < static_cast<int>(evMxd.fNtracks) && !stopMix){
      while ((ievSamp >= evq.size()) && !stopMix) {
        bool accept_ev = selEv(jev++);
        stopMix = (jev >= (nEntries));
        if (accept_ev) {
          miniEvent ev_tmp(fZvtxMask, fTriggerMask, fNtracklets, fV0Multiplicity, fNtracks, tracks);
          evq.emplace_back(ev_tmp);
        }
      }
      int iCB = hCentTmp.FindBin(evMxd.fV0Multiplicity);
//      bool procThisEv = gRandom->Rndm() > 0.8 ? 1 : 0;

      if ((hVtxTmp.FindBin(evq[ievSamp].fZvtxMask) == hVtxTmp.FindBin(evMxd.fZvtxMask)) && (hCentMidTmp.FindBin(evq[ievSamp].fV0Multiplicity) == hCentMidTmp.FindBin(evMxd.fV0Multiplicity)) && (hMultTmp[iCB - 1]->FindBin(evq[ievSamp].fNtracks) == hMultTmp[iCB - 1]->FindBin(evMxd.fNtracks)) && !stopMix && ievSamp < evq.size()) { // && procThisEv) {

        if (!(i%10000)) std::cout << "n_ev = " << i << ", ntr = "<< static_cast<int>(evq[ievSamp].fNtracks) << ", np = "<< static_cast<int>(evq[ievSamp].fTracks.size()) << ", evq.size() = " << evq.size() << ", j_ev = " << jev << ", ievSamp = " << ievSamp << std::endl;
        int ntrk_tmp = static_cast<int>(evq[ievSamp].fNtracks);
        int npap_tmp = static_cast<int>(evq[ievSamp].fTracks.size());
        //double frac_pap = npap_tmp / ntrk_tmp; // fraction of protons in tracks
        if (gRandom->Uniform(ntrk_tmp) < npap_tmp) { // && npap_tmp > 0 && ntrk_tmp > 0) {
          int rndm_idx = gRandom->Uniform(static_cast<int>(evq[ievSamp].fTracks.size()));
//          if (evq[ievSamp].fTracks[rndm_idx].fGenPt > 0.4 && evq[ievSamp].fTracks[rndm_idx].fGenPt < 1.6)
//          if (std::abs(evq[ievSamp].fTracks[rndm_idx].fGenPt) > 0.4 && std::abs(evq[ievSamp].fTracks[rndm_idx].fGenPt) < 1.6)
          if (evq[ievSamp].fTracks[rndm_idx].fPt < -0.4 && evq[ievSamp].fTracks[rndm_idx].fPt > -1.1) // for pos Mix :: TODO: change to < for neg tracks mixing
//            if (evq[ievSamp].fTracks[rndm_idx].fPt > 0.4 && evq[ievSamp].fTracks[rndm_idx].fPt < 1.6)
            evMxd.fTracks.emplace_back(evq[ievSamp].fTracks[rndm_idx]);
        }
        inspectedEvents++;
      }
      ievSamp++;
    }

    if (stopMix) {
      std::cout << "Mixing stopped" << std::endl;
      break;
    }

    _fZvtxMask = evMxd.fZvtxMask;
    _fTriggerMask = evMxd.fTriggerMask;
    _fNtracklets = evMxd.fNtracklets;
    _fV0Multiplicity = evMxd.fV0Multiplicity;
    _fNtracks = evMxd.fNtracks;

    _tracks->Clear();
    TClonesArray &_tr = *_tracks;

    // fill tracks array
    int it{0};
    for (int itrk{0}; itrk < evMxd.fTracks.size(); ++itrk) {
      new (_tr[it]) miniTrack();
      auto _trk = dynamic_cast<miniTrack*>(_tr[it++]);
      _trk->fPt = evMxd.fTracks[itrk].fPt;
      _trk->fEtaMask = evMxd.fTracks[itrk].fEtaMask;
      _trk->fSelMask = evMxd.fTracks[itrk].fSelMask;
      _trk->fOuterPID = evMxd.fTracks[itrk].fOuterPID;
      _trk->fGenPt = evMxd.fTracks[itrk].fGenPt;
      _trk->fGenEtaMask = evMxd.fTracks[itrk].fGenEtaMask;
      _trk->fIsReco = evMxd.fTracks[itrk].fIsReco;
    }
    _t->Fill();
  }


  w.Stop();
  w.Print();

  fo.cd();
  _t->Write();

  fo.Close();
  f.Close();
}
