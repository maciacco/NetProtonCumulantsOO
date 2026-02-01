min=$1
max=$2

root -b -l <<EOF
///.L La2PrPt.cxx
///La2PrPt()

.L ReadTree.cxx
ReadTree("newTree_LHC25h3_567911", "LHC25h3_567911_pid", ${min}, ${max}, true, true)

///.L ReadTree.cxx
///ReadTree("newTree_LHC22f3_20250221", "LHC22f3_wd", ${min}, ${max}, true, 1)

//.L PrEffwFD.cxx
//PrEffwFD("LHC25h3_5679110_var", "", "prEff_567911", ${min}, ${max})

//.L ReadTree.cxx
//ReadTree("newTree_LHC25h3_566293", "LHC25ae_569878", ${min}, ${max}, true, false)
//ReadTree("newTree_LHC18pp_20250221_HM", "LHC18ppTrig_HM", ${min}, ${max}, false)

//.L ProcessTuple.cxx+
//.L ProcessTupleSingleParticleHighOrder.cxx+
.q
EOF

#cat cmdz | xargs -P 20 -I CMD bash -c CMD
