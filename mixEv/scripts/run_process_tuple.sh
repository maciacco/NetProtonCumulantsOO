iS="$1"

root -b -l <<EOF
.L ProcessTupleSingleParticleHighOrder.cxx+
ProcessTupleSingleParticleHighOrder($iS, 363, 364, false)
//.L ProcessTuple.cxx+
//ProcessTuple($iS, 81, 82, true)
.q
EOF
