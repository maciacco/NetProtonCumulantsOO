min=$1
max=$2

root -b -l <<EOF
///.L La2PrPt.cxx
///La2PrPt()

// TODO: reactivate after closure
.L ReadTree.cxx
ReadTree("662611/newTree_LHC25h3_662611" /*"newTree_LHC25h3_613747"*/ /*"newTreemc"*/, "LHC25h3_662611", ${min}, ${max}, true, true)

///.L ReadTree.cxx
///ReadTree("newTree_LHC22f3_20250221", "LHC22f3_wd", ${min}, ${max}, true, 1)

// TODO: reactivate after closure
.L PrEffwFD.cxx
PrEffwFD("LHC25h3_6626110_var", "", "prEff_662611", ${min}, ${max})

//.L ReadTree.cxx
//ReadTree("newTree_LHC25h3_567911", "LHC25ae_full", ${min}, ${max}, true, false)
//ReadTree("newTree_LHC18pp_20250221_HM", "LHC18ppTrig_HM", ${min}, ${max}, false)

//.L ProcessTuple.cxx+
//.L ProcessTupleSingleParticleHighOrder.cxx+
.q
EOF

#cat cmdz | xargs -P 20 -I CMD bash -c CMD
