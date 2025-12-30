iS="$1"
vmin=$2
vmax=$3

root -b -l <<EOF
//.L ProcessTupleSingleParticleHighOrder.cxx+
//ProcessTupleSingleParticleHighOrder($iS, 81, 82, false)
.L ProcessTuple.cxx+
ProcessTuple($iS, $vmin, $vmax, false) // TODO: change for data processing
.q
EOF
