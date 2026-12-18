#!/bin/bash

runForBoards() {
    for filename in ../testboards/*.txt; do
        (./sudoku "$filename") > /dev/null
        if [ $? -ne 0 ]; then
            echo "${filename} ... cannot be solved"
            continue
        fi
        if [ -z "$1" ]; then
            echo "${filename} ... check"
        else
            occur=$(cat outputs/code_steps.tex | grep -c "$1")
            if [ $occur -ne 0 ]; then
                echo "----------------"
                echo "${filename}    (${occur} occurrence/s)"
                echo "----------------"
                cat outputs/code_steps.tex | grep "$1" | head -5
            fi
        fi
    done
}

cd solver

make

if [ -z "$1" ]; then
    { runtime=$((time runForBoards) 2>&1 >&3 3>&-); } 3>&1
    runtime=$(echo "$runtime" | grep real | awk '{ print $2 }')
    echo ""
    echo "Total runtime: ${runtime}"
else
    echo "Search for '$1' in Latex code..."
    runForBoards "$1"
fi

cd ..