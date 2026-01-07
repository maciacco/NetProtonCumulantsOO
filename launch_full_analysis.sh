# generate commands (4 was already run, so it does not appear in this list) TODO: check for the future if needed
declare -a sys_vars=(40 49 58 94 121 130 139 148 166 175 193 202 211 220 238 265 283 292 328 337 355 364 373 382 400 418 445 508 517 526 535 544 553 571 580 598 616 643 652 697 706 715)

for i in ${sys_vars[@]}; do

    echo Processing variation ${i}...

    v_po=$[ ${i} + 1 ]

#    . launch.sh ${i} ${v_po}

done


for i in ${sys_vars[@]}; do

    v_po=$[ ${i} + 1 ]

    echo -e ". launch_cent.sh ${i} ${v_po} \"newTree_LHC25ae_full_0\" \"LHC25ae_full_0_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_LHC25ae_full_1\" \"LHC25ae_full_1_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_LHC25ae_full_2\" \"LHC25ae_full_2_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_LHC25ae_full_3\" \"LHC25ae_full_3_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_LHC25ae_full_4\" \"LHC25ae_full_4_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_LHC25ae_full_5\" \"LHC25ae_full_5_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_LHC25ae_full_6\" \"LHC25ae_full_6_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_LHC25ae_full_7\" \"LHC25ae_full_7_\"" > cmd_full
    echo -e "cd results/MB && . merge.sh ${i}\ncd /home/mciacco/NetProtonCumulantsOO" > merge
    echo -e ". scripts/run_process_tuple.sh 0 ${i} ${v_po}\n. scripts/run_process_tuple.sh 1 ${i} ${v_po}\n. scripts/run_process_tuple.sh 2 ${i} ${v_po}\n. scripts/run_process_tuple.sh 3 ${i} ${v_po}\n. scripts/run_process_tuple.sh 4 ${i} ${v_po}\n. scripts/run_process_tuple.sh 5 ${i} ${v_po}\n. scripts/run_process_tuple.sh 6 ${i} ${v_po}\n. scripts/run_process_tuple.sh 7 ${i} ${v_po}\n. scripts/run_process_tuple.sh 8 ${i} ${v_po}\n. scripts/run_process_tuple.sh 9 ${i} ${v_po}\n. scripts/run_process_tuple.sh 10 ${i} ${v_po}\n. scripts/run_process_tuple.sh 11 ${i} ${v_po}\n. scripts/run_process_tuple.sh 12 ${i} ${v_po}\n. scripts/run_process_tuple.sh 13 ${i} ${v_po}\n. scripts/run_process_tuple.sh 14 ${i} ${v_po}\n. scripts/run_process_tuple.sh 15 ${i} ${v_po}\n. scripts/run_process_tuple.sh 16 ${i} ${v_po}\n. scripts/run_process_tuple.sh 17 ${i} ${v_po}\n. scripts/run_process_tuple.sh 18 ${i} ${v_po}\n. scripts/run_process_tuple.sh 19 ${i} ${v_po}" > cmdz_full

    # run read tree
    cat cmd_full | xargs -P 8 -I CMD bash -c CMD

    # merge files
    cat merge | xargs -P 1 -I CMD bash -c CMD

    # run tuple2hist
    cat cmdz_full | xargs -P 20 -I CMD bash -c CMD

    # remove intermediate files
    rm -rf results/MB/LHC25ae_full_*.root

done

