iS="$1"
vmin=$2
vmax=$3

root -b -l <<EOF
//.L ProcessTupleSingleParticleHighOrder.cxx+
//ProcessTupleSingleParticleHighOrder($iS, $vmin, $vmax, false)
.L ProcessTuple.cxx+
ProcessTuple($iS, $vmin, $vmax, false) // TODO: change for data processing
.q
EOF
