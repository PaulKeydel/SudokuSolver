#!/bin/bash

cd solver

make

start=$(date +%s)
for filename in ../testboards/*.txt; do
    (./sudoku "$filename") > /dev/null
    if [ $? -eq 0 ]
    then
        echo "${filename} ... check"
    else
        echo "${filename} ... cannot be solved"
    fi
done
end=$(date +%s)
runtime=$((end-start))
echo "Total runtime (in sec): ${runtime}"

cd ..