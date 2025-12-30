min=$1
max=$2
fname=$3
oname=$4

ffname=\"$fname\"
ofname=\"$oname\"

root -b -l <<EOF

///.L La2PrPt.cxx
///La2PrPt()

//.L ReadTree.cxx
//ReadTree("newTree_LHC25h3", "LHC25h3", ${min}, ${max}, true)

///.L ReadTree.cxx
///ReadTree("newTree_LHC22f3_20250221", "LHC22f3_wd", ${min}, ${max}, true, 1)

//.L PrEffwFD.cxx
//PrEffwFD("LHC25h30_var", "", "prEff", ${min}, ${max})

//.L ReadTree.cxx
//ReadTree("newTree_LHC25ae", "LHC25ae_MB", ${min}, ${max}, false)

.L ReadTreeMixEv.cxx
ReadTreeMixEv(${ffname}, ${ofname}, ${min}, ${max}, 0)

//.L ProcessTuple.cxx+
//.L ProcessTupleSingleParticleHighOrder.cxx+

.q
EOF

#cat cmdz | xargs -P 20 -I CMD bash -c CMD
