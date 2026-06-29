# generate commands (368 -> standard cuts already run) # (244 285 290 291 300 312 332 334 335 347 356 371 377 407 424 456 458 470 472 486 514 515 528 557 563 599 610 628)
declare -a sys_vars=(368) # 244 285 290 291 300 312 332 334 335 347 356 371 377 407 424 456 458 470 472 486 514 515 528 557 563 599 610 628 640 701 6 10 29 42 58 72 98 100 128 145 148 168 171 205 208 237)

 # 368 244 285 290 291 300 312 332 334 335 347 356 371 377 407 424 456 458 470 472 486

for i in ${sys_vars[@]}; do

    echo Processing variation ${i}...

    v_po=$[ ${i} + 1 ]

#   . launch.sh ${i} ${v_po}

# reactivate to rerun eff
    rm -rf results/MB/LHC25h3_*.root
done


for i in ${sys_vars[@]}; do

    v_po=$[ ${i} + 1 ]

#    echo -e ". launch_cent.sh ${i} ${v_po} \"newTreeDataSmall_0\" \"LHC25ae_full_0_\"\n. launch_cent.sh ${i} ${v_po} \"newTreeDataSmall_1\" \"LHC25ae_full_1_\"\n. launch_cent.sh ${i} ${v_po} \"newTreeDataSmall_2\" \"LHC25ae_full_2_\"\n. launch_cent.sh ${i} ${v_po} \"newTreeDataSmall_3\" \"LHC25ae_full_3_\"\n. launch_cent.sh ${i} ${v_po} \"newTreeDataSmall_4\" \"LHC25ae_full_4_\"\n. launch_cent.sh ${i} ${v_po} \"newTreeDataSmall_5\" \"LHC25ae_full_5_\"\n. launch_cent.sh ${i} ${v_po} \"newTreeDataSmall_6\" \"LHC25ae_full_6_\"\n. launch_cent.sh ${i} ${v_po} \"newTreeDataSmall_7\" \"LHC25ae_full_7_\"" > cmd_full

# NEGMIX
    echo -e ". launch_cent.sh ${i} ${v_po} \"newTree_AO2D_0_\" \"LHC25ae_full_0_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_AO2D_1_\" \"LHC25ae_full_1_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_AO2D_2_\" \"LHC25ae_full_2_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_AO2D_3_\" \"LHC25ae_full_3_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_AO2D_4_\" \"LHC25ae_full_4_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_AO2D_5_\" \"LHC25ae_full_5_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_AO2D_6_\" \"LHC25ae_full_6_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_AO2D_7_\" \"LHC25ae_full_7_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_AO2D_8_\" \"LHC25ae_full_8_\"\n. launch_cent.sh ${i} ${v_po} \"newTree_AO2D_9_\" \"LHC25ae_full_9_\"" > cmd_full

#POSMIX
#    echo -e ". launch_cent.sh ${i} ${v_po} \"679097/newTree_LHC25ae_full_0"" \"LHC25ae_full_0_\"\n. launch_cent.sh ${i} ${v_po} \"679097/newTree_LHC25ae_full_1\" \"LHC25ae_full_1_\"\n. launch_cent.sh ${i} ${v_po} \"679097/newTree_LHC25ae_full_2\" \"LHC25ae_full_2_\"\n. launch_cent.sh ${i} ${v_po} \"679097/newTree_LHC25ae_full_3\" \"LHC25ae_full_3_\"\n. launch_cent.sh ${i} ${v_po} \"679097/newTree_LHC25ae_full_4\" \"LHC25ae_full_4_\"\n. launch_cent.sh ${i} ${v_po} \"679097/newTree_LHC25ae_full_5\" \"LHC25ae_full_5_\"\n. launch_cent.sh ${i} ${v_po} \"679097/newTree_LHC25ae_full_6\" \"LHC25ae_full_6_\"\n. launch_cent.sh ${i} ${v_po} \"679097/newTree_LHC25ae_full_7\" \"LHC25ae_full_7_\"" > cmd_full
    echo -e "cd results/MB && . merge.sh ${i}\ncd /home/mciacco/NetProtonCumulantsPPrun3/NetProtonCumulantsOO" > merge
    echo -e ". scripts/run_process_tuple.sh 0 ${i} ${v_po}\n. scripts/run_process_tuple.sh 1 ${i} ${v_po}\n. scripts/run_process_tuple.sh 2 ${i} ${v_po}\n. scripts/run_process_tuple.sh 3 ${i} ${v_po}\n. scripts/run_process_tuple.sh 4 ${i} ${v_po}\n. scripts/run_process_tuple.sh 5 ${i} ${v_po}\n. scripts/run_process_tuple.sh 6 ${i} ${v_po}\n. scripts/run_process_tuple.sh 7 ${i} ${v_po}\n. scripts/run_process_tuple.sh 8 ${i} ${v_po}\n. scripts/run_process_tuple.sh 9 ${i} ${v_po}\n. scripts/run_process_tuple.sh 10 ${i} ${v_po}\n. scripts/run_process_tuple.sh 11 ${i} ${v_po}\n. scripts/run_process_tuple.sh 12 ${i} ${v_po}\n. scripts/run_process_tuple.sh 13 ${i} ${v_po}\n. scripts/run_process_tuple.sh 14 ${i} ${v_po}\n. scripts/run_process_tuple.sh 15 ${i} ${v_po}\n. scripts/run_process_tuple.sh 16 ${i} ${v_po}\n. scripts/run_process_tuple.sh 17 ${i} ${v_po}\n. scripts/run_process_tuple.sh 18 ${i} ${v_po}\n. scripts/run_process_tuple.sh 19 ${i} ${v_po}" > cmdz_full

    # run read tree
    cat cmd_full | xargs -P 10 -I CMD bash -c CMD

    # merge files
    cat merge | xargs -P 1 -I CMD bash -c CMD

    # run tuple2hist
    cat cmdz_full | xargs -P 20 -I CMD bash -c CMD

    # remove intermediate files
#    rm -rf results/MB/LHC25ae_full_*.root

done

