#include <TFile.h>
#include <ROOT/RDataFrame.hxx>

void PlotMults(const char* fname = /*"/data/mciacco/NetP/downloadsSmall/outfile.root"*/"/data/mciacco/NetP/PPrun3/newTree_merged.root", const char* tname = "newtree"){
  ROOT::EnableImplicitMT(4);
  ROOT::RDataFrame df(tname, fname);
  TFile *out = TFile::Open("mulPlotsOutFileTheFist.root", "recreate");
  auto h2 = df.Filter("std::abs(fZvtxMask) < 80 && /*(fTriggerMask & 0x0) == 0x0 &&*/ fCentrality < 100")
              .Histo2D({"hTracksVsMult", ";Multiplicity (%);#it{N}_{Tracks}", 100, 0, 100, 200, 0, 200}, "fCentrality", "fNtracks");
  out->cd();
  h2->Write();
  out->Close();
}

