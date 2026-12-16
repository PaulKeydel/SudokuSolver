#!/bin/bash

runForBoards() {
    for filename in ../testboards/*.txt; do
        (./sudoku "$filename") > /dev/null
        if [ $? -eq 0 ]
        then
            echo "${filename} ... check"
            #the following line is for debugging with Latex code
            #cat outputs/code_steps.tex | grep "Two same-colored cells"
        else
            echo "${filename} ... cannot be solved"
        fi
    done
}

cd solver

make

{ runtime=$((time runForBoards) 2>&1 >&3 3>&-); } 3>&1
runtime=$(echo "$runtime" | grep real | awk '{ print $2 }')
echo ""
echo "Total runtime: ${runtime}"

cd ..