#include <iostream>

#include <TAxis.h>
#include <TTree.h>
#include <TFile.h>
#include "utils.h"

void AOD2TTreeCent(const char *inFile = "AO2Ddata"/*"../../../../data/mciacco/NetP/downloadsPosMix/AO2D2"*/, const char *outFile = "newTreeDataSmall"/*"../../../../data/mciacco/NetP/downloadsPosMix/newTree_AO2D2"*/, const bool isMC = false){
//  TFile *fout = TFile::Open(Form("%s/%s.root", kResDir, outFile), "recreate");

  TFile *fout[kNCentBins];
  TTree *new_tree[kNCentBins];
  for (int iC{0}; iC < kNCentBins; ++iC){
    fout[iC] = TFile::Open(Form("%s/%s_%d.root", kResDir, outFile, iC), "recreate");
    new_tree[iC] = new TTree("newtree", Form("new tree %d", iC));
  }

  TClonesArray *tracks[kNCentBins];
  for (int iC{0}; iC < kNCentBins; ++iC){
    tracks[iC] = new TClonesArray("miniTrack");
  }
  char zvtxMask[kNCentBins]{0};
  uint8_t triggerMask[kNCentBins]{0u};
  uint8_t ntracklets[kNCentBins]{0u};
  uint8_t v0Multiplicity[kNCentBins]{0u};
  uint8_t ntracks[kNCentBins]{0u};
  TAxis axCentTmp(kNCentBins, kCentBins);
  for (int iC{0}; iC < kNCentBins; ++iC){
    new_tree[iC]->Branch("fZvtxMask", &zvtxMask[iC]);
    new_tree[iC]->Branch("fTriggerMask", &triggerMask[iC]);
    new_tree[iC]->Branch("fNtracklets", &ntracklets[iC]);
    new_tree[iC]->Branch("fCentrality", &v0Multiplicity[iC]);
    new_tree[iC]->Branch("fNtracks", &ntracks[iC]);
    new_tree[iC]->Branch("fTracks", &(*tracks[iC]));
  }

  // track table (w/ MC info)
  float fPt = 0.f;
  char fEtaMask = 0;
  int fSelMask = 0;
  float fOuterPID = 0.f;
  float fGenPt = -999.f;
  char fGenEtaMask = 100;
  bool fIsReco = 0;
  int32_t fIndexMiniCollTables = 0;

  // collision table
  int64_t icoll = 0;
  char fZvtxMask = 0;
  uint8_t fTriggerMask = 0;
  uint8_t fNtracklets = 0u;
  uint8_t fV0Multiplicity = 0u;
  uint8_t fNtracks = 0u;

  TFile *_file0 = TFile::Open(Form("%s/%s.root", kDataDir, inFile));
  auto _list_keys = _file0->GetListOfKeys();
  for (auto _key : *_list_keys) {
    const char* c_keyName = _key->GetName();
    string keyName(c_keyName);
    if (keyName.find("DF_") != 0)
      continue;

    TTree *_tree_coll = (TTree*)_file0->Get(Form("%s/O2minicolltable", c_keyName));
    TTree *_tree_trk = (TTree*)_file0->Get(Form("%s/O2%sminitrktable", c_keyName, isMC ? "mc" : ""));
    int64_t ncoll = _tree_coll->GetEntries();
    int64_t ntrk = _tree_trk->GetEntries();

    _tree_trk->SetBranchAddress("fIndexMiniCollTables", &fIndexMiniCollTables);
    _tree_trk->SetBranchAddress("fPt", &fPt);
    _tree_trk->SetBranchAddress("fEtaMask", &fEtaMask);
    _tree_trk->SetBranchAddress("fSelMask", &fSelMask);
    _tree_trk->SetBranchAddress("fOuterPID", &fOuterPID);
    if (isMC) {
      _tree_trk->SetBranchAddress("fGenPt", &fGenPt);
      _tree_trk->SetBranchAddress("fGenEtaMask", &fGenEtaMask);
      _tree_trk->SetBranchAddress("fIsReco", &fIsReco);
    }

    _tree_coll->SetBranchAddress("fZvtxMask", &fZvtxMask);
    _tree_coll->SetBranchAddress("fTriggerMask", &fTriggerMask);
    _tree_coll->SetBranchAddress("fCBMultiplicity", &fNtracklets);
    _tree_coll->SetBranchAddress("fCentrality", &fV0Multiplicity);
    _tree_coll->SetBranchAddress("fNtracks", &fNtracks);

    int64_t itrk = 0;
    for (int64_t ic = 0; ic < ncoll; ++ic) {
      if (!(ic % 1000000)) std::cout << ic << std::endl;
      int it = 0;
// std::cout << static_cast<int>(fV0Multiplicity) << std::endl;
      _tree_coll->GetEntry(ic);
      if (static_cast<int>(fV0Multiplicity) < 0 || static_cast<int>(fV0Multiplicity) > 79) continue;
      int iC = axCentTmp.FindBin(static_cast<int>(fV0Multiplicity)) - 1;
//std::cout << iC << std::endl;
      tracks[iC]->Clear();
      TClonesArray &tr = *tracks[iC];

      zvtxMask[iC] = fZvtxMask;
      triggerMask[iC] = fTriggerMask;
      ntracklets[iC] = fNtracklets;
      v0Multiplicity[iC] = fV0Multiplicity;
      ntracks[iC] = fNtracks;

      // fill tracks array
      for (; itrk < ntrk; ++itrk) {
        _tree_trk->GetEntry(itrk);
        if (fIndexMiniCollTables == ic) {
          new (tr[it]) miniTrack();
          auto trk = dynamic_cast<miniTrack*>(tr[it++]);
          trk->fPt = fPt;
          trk->fEtaMask = fEtaMask;
          trk->fSelMask = fSelMask;
          trk->fOuterPID = fOuterPID;
          trk->fGenPt = fGenPt;
          trk->fGenEtaMask = fGenEtaMask;
          trk->fIsReco = fIsReco;
        }
        else if (fIndexMiniCollTables > ic) {
          itrk--;
          break;
        }
      }

      new_tree[iC]->Fill();
    }
  }

  for (int iC{0}; iC < kNCentBins; ++iC){
    fout[iC]->cd();
    new_tree[iC]->Write();
    fout[iC]->Close();
  }
}
