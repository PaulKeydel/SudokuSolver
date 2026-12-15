#include "solver.h"
#include <cassert>
#include <iostream>
#include <sstream>

using namespace std;


bool CandSet::remove(CandSet set)
{
    int lcbefore = this->size();
    for (auto it = set.begin(); it != set.end(); ++it)
    {
        assert((*it > 0) && (*it < 10));
        data.erase(*it);
    }
    int lcafter = this->size();
    return lcbefore > lcafter;
}

string CandSet::to_string()
{
    ostringstream stream;
    copy(data.begin(), data.end(), ostream_iterator<int>(stream, ","));
    string res = stream.str().substr(0, stream.str().size() - 1);
    return "{" + res + "}";
}

bool CandSet::operator==(CandSet& op)
{
    return this->data == op.data;
}

bool CandSet::operator!=(CandSet& op)
{
    return this->data != op.data;
}

CandSet CandSet::operator-(CandSet op)
{
    CandSet dummy;
    set_difference(data.begin(), data.end(), op.data.begin(), op.data.end(), inserter(dummy.data, dummy.data.begin()));
    return dummy;
}

CandSet CandSet::operator&&(CandSet op)
{
    CandSet dummy;
    set_intersection(data.begin(), data.end(), op.data.begin(), op.data.end(), inserter(dummy.data, dummy.data.begin()));
    return dummy;
}

CandSet CandSet::operator+(CandSet op)
{
    CandSet dummy;
    dummy.data.insert(data.begin(), data.end());
    dummy.data.insert(op.data.begin(), op.data.end());
    return dummy;
}

CandSet& CandSet::operator+=(CandSet op)
{
    data.insert(op.data.begin(), op.data.end());
    return *this;
}

CandSet& CandSet::operator-=(CandSet op)
{
    *this = *this - op;
    return *this;
}

CandSet& CandSet::operator=(const CandSet op)
{
    data = op.data;
    return *this;
}


Cell Cell::operator=(const Cell& other)
{
    this->val        = other.val;
    this->row        = other.row;
    this->col        = other.col;
    this->blk        = other.blk;
    this->blkidx     = other.blkidx;
    this->rowBlkPos  = other.rowBlkPos;
    this->colBlkPos  = other.colBlkPos;
    this->pairColor  = other.pairColor;
    this->candidates = other.candidates;
    return *this;
}

void Cell::init(int idx, int digit)
{
    val = digit;
    row = idx / 9;
    col = idx % 9;
    blk = 3 * (row / 3) + (col / 3);
    blkidx = 3 * (row % 3) + (col % 3);
    rowBlkPos = 3 * (row / 3);
    colBlkPos = 3 * (col / 3);
    pairColor = -1;
}

string Cell::cord2str()
{
    return "(" + to_string(row) + ", " + to_string(col) + ")";
}

string Cell::cand2str()
{
    return lc() == 0 ? "{}" : candidates.to_string();
}


Cell& Board::operator[](int i)
{
    return b[i];
}

Board& Board::operator=(Board& other)
{
    for (int k = 0; k < 81; k++) b[k] = other[k];
    return *this;
}

Cell& Board::at(int row, int col)
{
    assert(col >= 0 && col < 9);
    assert(row >= 0 && row < 9);
    return b.at(9 * row + col);
}

Cell& Board::atBlock(int block, int index)
{
    assert(block >= 0 && block < 9);
    assert(index >= 0 && index < 9);
    int row_ = 3 * (block / 3) + (index / 3);
    int col_ = 3 * (block % 3) + (index % 3);
    return b.at(9 * row_ + col_);
}

bool Board::isInCol(int col, int digit, bool includeCands)
{
    assert(col >= 0 && col < 9);
    int i = 0;
    bool found = false;
    while (i < 9 && !found)
    {
        found = at(i, col).val == digit;
        if (!found && includeCands) found = at(i, col).candidates.contain(digit);
        i++;
    }
    return found;
}

bool Board::isInRow(int row, int digit, bool includeCands)
{
    assert(row >= 0 && row < 9);
    int i = 0;
    bool found = false;
    while (i < 9 && !found)
    {
        found = at(row, i).val == digit;
        if (!found && includeCands) found = at(row, i).candidates.contain(digit);
        i++;
    }
    return found;
}

bool Board::isInBlock(int block, int digit, bool includeCands)
{
    assert(block >= 0 && block < 9);
    int i = 0;
    bool found = false;
    while (i < 9 && !found)
    {
        found = atBlock(block, i).val == digit;
        if (!found && includeCands) found = atBlock(block, i).candidates.contain(digit);
        i++;
    }
    return found;
}

bool Board::isValid()
{
    for (int dig = 1; dig < 10; dig++)
    {
        for (int idx = 0; idx < 9; idx++)
        {
            if (!(isInBlock(idx, dig, true) && isInCol(idx, dig, true) && isInRow(idx, dig, true)))
            {
                return false;
            }
        }
    }
    return true;
}

bool Board::isSolved()
{
    for (Cell& cell : *this)
    {
        if (cell.isGap()) return false;
    }
    return isValid();
}

void Board::fillCands()
{
    for (Cell& cell : *this)
    {
        cell.candidates.clear();
        if (!cell.isGap()) continue;
        for (int dig = 1; dig < 10; dig++)
        {
            if (!(isInRow(cell.row, dig) || isInCol(cell.col, dig) || isInBlock(cell.blk, dig)))
            {
                cell.candidates.insert(dig);
            }
        }
    }
}

string Board::to_text()
{
    string boardText = "";
    for (int row = 0; row < 9; row++)
    {
        for (int col = 0; col < 9; col++)
        {
            boardText += to_string(this->at(row, col).val);
            if (col < 8) boardText += " ";
        }
        boardText += "\n";
    }
    return boardText;
}


void Solver::appendSolvStep(int row, int col, string text)
{
    pair<int, string> p = make_pair(9 * row + col, text);
    solvingSteps.push_back(p);
    //add latex code
    latexCode += "\\section{" + text + "}\n" + "\\sudoku{\n";
    for (Cell& cell : *this)
    {
        if (cell.col == 0) latexCode += "    ";
        if (row == cell.row && col == cell.col)
        {
            if (cell.lc() == 0) latexCode += "\\valg{" + to_string(cell.val) + "}";
            if (cell.lc() > 0) latexCode += "\\candg" + cell.cand2str();
        }
        else
        {
            if (cell.lc() == 0) latexCode += "\\val{" + to_string(cell.val) + "}";
            if (cell.lc() > 0) latexCode += "\\cand" + cell.cand2str();
        }
        if (cell.col < 8) latexCode += ", ";
        if (cell.col == 8 && cell.row < 8) latexCode += ",\n";
    }
    latexCode += "\n}\n";
}

string Solver::getStepsText()
{
    string stepsText = "";
    for (pair<int, string>& step : solvingSteps)
    {
        int row = get<0>(step) / 9;
        int col = get<0>(step) % 9;
        string text = get<1>(step);
        stepsText += "(" + to_string(row) + ", " + to_string(col) + "): " + text + "\n";
    }
    return stepsText;
}

string Solver::getLatexCode()
{
    //add backslashes in Latex code
    size_t n = 0;
    while ((n = latexCode.find(" {", n)) != string::npos)
    {
        latexCode.replace(n, 2, " \\{");
        n += 3;
    }
    n = 0;
    while ((n = latexCode.find("} ", n)) != string::npos)
    {
        latexCode.replace(n, 2, "\\} ");
        n += 3;
    }
    return latexCode;
}

CandSet Solver::collectCands(Cell& cell, const char selectMode, vector<int> exclude)
{
    CandSet _union;
    for (int i = 0; i < 9; i++)
    {
        if (find(exclude.begin(), exclude.end(), i) != exclude.end())
        {
            continue;
        }
        if (tolower(selectMode) == 'r')
        {
            if (selectMode == 'r' && (i < cell.colBlkPos || i >= cell.colBlkPos + 3)) continue;
            _union = _union + at(cell.row, i).candidates;
        }
        else if (tolower(selectMode) == 'c')
        {
            if (selectMode == 'c' && (i < cell.rowBlkPos || i >= cell.rowBlkPos + 3)) continue;
            _union = _union + at(i, cell.col).candidates;
        }
        else if (selectMode == 'B')
        {
            _union = _union + atBlock(cell.blk, i).candidates;
        }
    }
    return _union;
}

bool Solver::updateCands(CandSet digits, Cell& cell, const char selectMode, vector<int> exclude)
{
    bool couldReduce = false;
    for (int idx = 0; idx < 9; idx++)
    {
        if (find(exclude.begin(), exclude.end(), idx) != exclude.end())
        {
            continue;
        }
        if (tolower(selectMode) == 'r')
        {
            if (selectMode == 'r' && (idx < cell.colBlkPos || idx >= cell.colBlkPos + 3)) continue;
            couldReduce |= at(cell.row, idx).candidates.remove(digits);
        }
        else if (tolower(selectMode) == 'c')
        {
            if (selectMode == 'c' && (idx < cell.rowBlkPos || idx >= cell.rowBlkPos + 3)) continue;
            couldReduce |= at(idx, cell.col).candidates.remove(digits);
        }
        else if (selectMode == 'B')
        {
            couldReduce |= atBlock(cell.blk, idx).candidates.remove(digits);
        }
    }
    return couldReduce;
}

void Solver::setFinalValue(Cell& cell)
{
    assert(cell.lc() == 1);
    assert(cell.isGap());
    int newDigit = cell.candidates.getCand(0);
    assert(newDigit > 0 && newDigit < 10);
    //update cand list in same row, in same col and block
    updateCands(cell.candidates, cell, 'R', vector<int>{cell.col});
    updateCands(cell.candidates, cell, 'C', vector<int>{cell.row});
    updateCands(cell.candidates, cell, 'B', vector<int>{cell.blkidx});
    //set digit and delete candidate
    cell.val = newDigit;
    cell.candidates.erase(newDigit);
}

bool Solver::checkCellForNakedSingle(Cell& cell, bool print_step)
{
    if (cell.lc() != 1)
    {
        return false;
    }
    setFinalValue(cell);
    if (print_step) appendSolvStep(cell.row, cell.col, "Naked Single");
    return true;
}

bool Solver::checkCellForHiddenSingle(Cell& cell, bool print_step)
{
    if (cell.lc() < 2)
    {
        return false;
    }
    CandSet uniqueC;
    //search along row and collect all other candidates
    uniqueC = cell.candidates - collectCands(cell, 'R', vector<int>{cell.col});
    if (uniqueC.size() == 1)
    {
        cell.candidates = uniqueC;
        setFinalValue(cell);
        if (print_step) appendSolvStep(cell.row, cell.col, "Hidden Single");
        return true;
    }
    //search along col and collect all other candidates
    uniqueC = cell.candidates - collectCands(cell, 'C', vector<int>{cell.row});
    if (uniqueC.size() == 1)
    {
        cell.candidates = uniqueC;
        setFinalValue(cell);
        if (print_step) appendSolvStep(cell.row, cell.col, "Hidden Single");
        return true;
    }
    //search within block and collect all other candidates
    uniqueC = cell.candidates - collectCands(cell, 'B', vector<int>{cell.blkidx});
    if (uniqueC.size() == 1)
    {
        cell.candidates = uniqueC;
        setFinalValue(cell);
        if (print_step) appendSolvStep(cell.row, cell.col, "Hidden Single");
        return true;
    }
    return false;
}

bool Solver::checkCellForNakedTuple(Cell& cell, bool print_step)
{
    if (cell.lc() < 2)
    {
        return false;
    }
    for (int idx0 = 0; idx0 < 9; idx0++)
    {
        for (int idx1 = idx0; idx1 < 9; idx1++) //idx1 >= idx0 is for speed-up
        {
            int tupleLen = (idx0 == idx1) ? 2 : 3;
            //look for a possible tuple in same row, including current cell
            Cell* cell1 = &at(cell.row, idx0);
            Cell* cell2 = &at(cell.row, idx1);
            if (cell1->lc() > 1 && cell2->lc() > 1 && cell1->col > cell.col)
            {
                CandSet u = cell.candidates + cell1->candidates + cell2->candidates;
                if (u.size() == tupleLen && updateCands(u, cell, 'R', vector<int>{cell.col, cell1->col, cell2->col}))
                {
                    if (print_step && tupleLen == 2) appendSolvStep(cell.row, cell.col, "Naked Pair with cell " + cell1->cord2str());
                    if (print_step && tupleLen == 3) appendSolvStep(cell.row, cell.col, "Naked Triplet in row with cell " + cell1->cord2str() + " and cell " + cell2->cord2str());
                    return true;
                }
            }
            //look for a possible tuple in same colunm, including current cell
            cell1 = &at(idx0, cell.col);
            cell2 = &at(idx1, cell.col);
            if (cell1->lc() > 1 && cell2->lc() > 1 && cell1->row > cell.row)
            {
                CandSet u = cell.candidates + cell1->candidates + cell2->candidates;
                if (u.size() == tupleLen && updateCands(u, cell, 'C', vector<int>{cell.row, cell1->row, cell2->row}))
                {
                    if (print_step && tupleLen == 2) appendSolvStep(cell.row, cell.col, "Naked Pair with cell " + cell1->cord2str());
                    if (print_step && tupleLen == 3) appendSolvStep(cell.row, cell.col, "Naked Triplet in col with cell " + cell1->cord2str() + " and cell " + cell2->cord2str());
                    return true;
                }
            }
            //look for a possible tuple in same in same block, including current cell
            cell1 = &atBlock(cell.blk, idx0);
            cell2 = &atBlock(cell.blk, idx1);
            if (cell1->lc() > 1 && cell2->lc() > 1 && cell1->blkidx > cell.blkidx)
            {
                CandSet u = cell.candidates + cell1->candidates + cell2->candidates;
                if (u.size() == tupleLen && updateCands(u, cell, 'B', vector<int>{cell.blkidx, cell1->blkidx, cell2->blkidx}))
                {
                    if (print_step && tupleLen == 2) appendSolvStep(cell.row, cell.col, "Naked Pair with cell " + cell1->cord2str());
                    if (print_step && tupleLen == 3) appendSolvStep(cell.row, cell.col, "Naked Triplet in block with cell " + cell1->cord2str() + " and cell " + cell2->cord2str());
                    return true;
                }
            }
        }
    }
    return false;
}

bool Solver::checkCellForHiddenTuple(Cell& cell, bool print_step)
{
    if (cell.lc() < 2)
    {
        return false;
    }
    CandSet uniqueC, allOtherC;
    for (int idx0 = 0; idx0 < 9; idx0++)
    {
        for (int idx1 = idx0; idx1 < 9; idx1++) //idx1 >= idx0 is for speed-up
        {
            int tupleLen = (idx0 == idx1) ? 2 : 3;
            //search for a tuple along row
            Cell* cell1 = &at(cell.row, idx0);
            Cell* cell2 = &at(cell.row, idx1);
            if (cell1->lc() > 1 && cell2->lc() > 1 && cell1->col > cell.col)
            {
                allOtherC = collectCands(cell, 'R', vector<int>{cell.col, cell1->col, cell2->col});
                uniqueC = (cell.candidates + cell1->candidates + cell2->candidates) - allOtherC;
                if (uniqueC.size() == tupleLen && (cell.candidates + cell1->candidates + cell2->candidates).size() > tupleLen)
                {
                    cell.candidates.remove(allOtherC);
                    cell1->candidates.remove(allOtherC);
                    cell2->candidates.remove(allOtherC);
                    if (print_step && tupleLen == 2) appendSolvStep(cell.row, cell.col, "Hidden Pair " + uniqueC.to_string() + " with cell " + cell1->cord2str());
                    if (print_step && tupleLen == 3) appendSolvStep(cell.row, cell.col, "Hidden Triplet " + uniqueC.to_string() + " in row with cell " + cell1->cord2str() + " and cell " + cell2->cord2str());
                    return true;
                }
            }
            //search for a tuple along col
            cell1 = &at(idx0, cell.col);
            cell2 = &at(idx1, cell.col);
            if (cell1->lc() > 1 && cell2->lc() > 1 && cell1->row > cell.row)
            {
                allOtherC = collectCands(cell, 'C', vector<int>{cell.row, cell1->row, cell2->row});
                uniqueC = (cell.candidates + cell1->candidates + cell2->candidates) - allOtherC;
                if (uniqueC.size() == tupleLen && (cell.candidates + cell1->candidates + cell2->candidates).size() > tupleLen)
                {
                    cell.candidates.remove(allOtherC);
                    cell1->candidates.remove(allOtherC);
                    cell2->candidates.remove(allOtherC);
                    if (print_step && tupleLen == 2) appendSolvStep(cell.row, cell.col, "Hidden Pair " + uniqueC.to_string() + " with cell " + cell1->cord2str());
                    if (print_step && tupleLen == 3) appendSolvStep(cell.row, cell.col, "Hidden Triplet " + uniqueC.to_string() + " in col with cell " + cell1->cord2str() + " and cell " + cell2->cord2str());
                    return true;
                }
            }
            //search tuple within block
            cell1 = &atBlock(cell.blk, idx0);
            cell2 = &atBlock(cell.blk, idx1);
            if (cell1->lc() > 1 && cell2->lc() > 1 && cell1->blkidx > cell.blkidx)
            {
                allOtherC = collectCands(cell, 'B', vector<int>{cell.blkidx, cell1->blkidx, cell2->blkidx});
                uniqueC = (cell.candidates + cell1->candidates + cell2->candidates) - allOtherC;
                if (uniqueC.size() == tupleLen && (cell.candidates + cell1->candidates + cell2->candidates).size() > tupleLen)
                {
                    cell.candidates.remove(allOtherC);
                    cell1->candidates.remove(allOtherC);
                    cell2->candidates.remove(allOtherC);
                    if (print_step && tupleLen == 2) appendSolvStep(cell.row, cell.col, "Hidden Pair " + uniqueC.to_string() + " with cell " + cell1->cord2str());
                    if (print_step && tupleLen == 3) appendSolvStep(cell.row, cell.col, "Hidden Triplet " + uniqueC.to_string() + " in block with cell " + cell1->cord2str() + " and cell " + cell2->cord2str());
                    return true;
                }
            }
        }
    }
    return false;
}

bool Solver::checkCellForXWing(Cell& cell, bool print_step)
{
    if (!cell.isGap())
    {
        return false;
    }
    int row = cell.row;
    int col = cell.col;
    CandSet singleCands, commonC;
    for (int r = row + 1; r < 9; r++)
    {
        for (int c = col + 1; c < 9; c++)
        {
            if (!(at(row, c).isGap() && at(r, col).isGap() && at(r, c).isGap()))
            {
                continue;
            }
            commonC = cell.candidates && at(row, c).candidates && at(r, col).candidates && at(r, c).candidates;
            //check conditions for x-wing column-wise
            singleCands = commonC - collectCands(cell, 'R', vector<int>{col, c}) - collectCands(at(r, col), 'R', vector<int>{col, c});
            if (singleCands.size() == 1)
            {
                //note: For && and || C++ does Short-circuit evaluation.
                if (updateCands(singleCands, cell, 'C', vector<int>{row, r}) | updateCands(singleCands, at(row, c), 'C', vector<int>{row, r}))
                {
                    if (print_step) appendSolvStep(row, col, "Column-wise X-Wing with diag cell " + at(r, c).cord2str());
                    return true;
                }
            }
            //check conditions for x-wing row-wise
            singleCands = commonC - collectCands(cell, 'C', vector<int>{row, r}) - collectCands(at(row, c), 'C', vector<int>{row, r});
            if (singleCands.size() == 1)
            {
                if (updateCands(singleCands, cell, 'R', vector<int>{col, c}) | updateCands(singleCands, at(r, col), 'R', vector<int>{col, c}))
                {
                    if (print_step) appendSolvStep(row, col, "Row-wise X-Wing with diag cell " + at(r, c).cord2str());
                    return true;
                }
            }
        }
    }
    return false;
}

bool Solver::checkCellForXYWing(Cell& cell, bool print_step)
{
    if (cell.lc() != 2)
    {
        return false;
    }
    int row = cell.row;
    int col = cell.col;
    for (int idx0 = 0; idx0 < 9; idx0++)
    {
        for (int idx1 = 0; idx1 < 9; idx1++)
        {
            //check if we have a xy pattern in row-column scenario
            Cell* xz = &at(row, idx1);
            Cell* yz = &at(idx0, col);
            Cell& ref = at(idx0, idx1);
            if (ref.row != row && ref.col != col && xz->lc() == 2 && yz->lc() == 2 && (cell.candidates + xz->candidates + yz->candidates).size() == 3 && (cell.candidates && xz->candidates && yz->candidates).size() == 0)
            {
                if (ref.candidates.remove(xz->candidates && yz->candidates))
                {
                    if (print_step) appendSolvStep(row, col, "XY wing with cell " + xz->cand2str() + " and cell " + yz->cand2str() + " ");
                    return true;
                }
            }
            //check if we have a xy pattern in block-row scenario
            xz = &at(row, idx0);
            yz = &atBlock(cell.blk, idx1);
            if (yz->row != row && xz->blk != yz->blk && xz->lc() == 2 && yz->lc() == 2 && (cell.candidates + xz->candidates + yz->candidates).size() == 3 && (cell.candidates && xz->candidates && yz->candidates).size() == 0)
            {
                CandSet rem = xz->candidates && yz->candidates;
                bool reducedCands = updateCands(rem, at(yz->row, xz->col), 'r') | updateCands(rem, cell, 'r');
                if (reducedCands)
                {
                    if (print_step) appendSolvStep(row, col, "XY wing in block-row scenario with cell " + xz->cand2str() + " and cell " + yz->cand2str() + " ");
                    return true;
                }
            }
            //check if we have a xy pattern in block-column scenario
            xz = &at(idx0, col);
            yz = &atBlock(cell.blk, idx1);
            if (yz->col != col && xz->blk != yz->blk && xz->lc() == 2 && yz->lc() == 2 && (cell.candidates + xz->candidates + yz->candidates).size() == 3 && (cell.candidates && xz->candidates && yz->candidates).size() == 0)
            {
                CandSet rem = xz->candidates && yz->candidates;
                bool reducedCands = updateCands(rem, at(xz->row, yz->col), 'c') | updateCands(rem, cell, 'c');
                if (reducedCands)
                {
                    if (print_step) appendSolvStep(row, col, "XY wing in block-column scenario with cell " + xz->cand2str() + " and cell " + yz->cand2str() + " ");
                    return true;
                }
            }
        }
    }
    return false;
}

bool Solver::checkCellForLockedCandsInBlocks(Cell& cell, bool print_step)
{
    if (cell.lc() < 2)
    {
        return false;
    }
    int row = cell.row;
    int col = cell.col;
    int rowstart = cell.rowBlkPos;
    int colstart = cell.colBlkPos;
    CandSet lockedCands;
    //check row-within-block scenario
    vector<int> sameRow = {at(row, colstart).blkidx, at(row, colstart + 1).blkidx, at(row, colstart + 2).blkidx};
    lockedCands = cell.candidates - collectCands(cell, 'B', sameRow);
    if (lockedCands.size() > 0 && updateCands(lockedCands, cell, 'R', vector<int>{colstart, colstart + 1, colstart + 2}))
    {
        if (print_step) appendSolvStep(row, col, "Cands " + lockedCands.to_string() + " are locked in row");
        return true;
    }
    //check col-within-block scenario
    vector<int> sameCol = {at(rowstart, col).blkidx, at(rowstart + 1, col).blkidx, at(rowstart + 2, col).blkidx};
    lockedCands = cell.candidates - collectCands(cell, 'B', sameCol);
    if (lockedCands.size() > 0 && updateCands(lockedCands, cell, 'C', vector<int>{rowstart, rowstart + 1, rowstart + 2}))
    {
        if (print_step) appendSolvStep(row, col, "Cands " + lockedCands.to_string() + " are locked in col");
        return true;
    }
    //check block-within-row scenario
    lockedCands = cell.candidates - collectCands(cell, 'R', vector<int>{colstart, colstart + 1, colstart + 2});
    vector<int> exclBlkRow = {at(cell.row, cell.colBlkPos).blkidx, at(cell.row, cell.colBlkPos + 1).blkidx, at(cell.row, cell.colBlkPos + 2).blkidx};
    if (lockedCands.size() > 0 && updateCands(lockedCands, cell, 'B', exclBlkRow))
    {
        if (print_step) appendSolvStep(row, col, "Cands " + lockedCands.to_string() + " are locked in block-row");
        return true;
    }
    //check block-within-colunm scenario
    lockedCands = cell.candidates - collectCands(cell, 'C', vector<int>{rowstart, rowstart + 1, rowstart + 2});
    vector<int> exclBlkCol = {at(cell.rowBlkPos, cell.col).blkidx, at(cell.rowBlkPos + 1, cell.col).blkidx, at(cell.rowBlkPos + 2, cell.col).blkidx};
    if (lockedCands.size() > 0 && updateCands(lockedCands, cell, 'B', exclBlkCol))
    {
        if (print_step) appendSolvStep(row, col, "Cands " + lockedCands.to_string() + " are locked in block-column");
        return true;
    }
    return false;
}

bool Solver::checkForIntersectingColorPairs(Cell& cell, bool print_step, Cell* curr, int color)
{
    if (cell.lc() != 2)
    {
        return false;
    }
    assert(color == 0 || color == 1);
    //initialize/reset color at start
    if (curr == nullptr)
    {
        for (Cell& c_ : *this) c_.pairColor = -1;
        curr = &cell;
    }
    //start the recursive coloring process and build the color tree
    assert(curr->lc() == 2);
    curr->pairColor  = color;
    int nextColor    = ~color & 1;
    CandSet candPair = cell.candidates;
    //check if open cells in block are in one line, i.e. in one row or in one column
    int numLeftCellsInBlk = 0;
    int relRow = -1;
    int relCol = -1;
    for (int bi = 0; bi < 9; bi++)
    {
        if (bi == curr->blkidx) continue;
        if (atBlock(curr->blk, bi).isGap())
        {
            numLeftCellsInBlk++;
            if (numLeftCellsInBlk == 1)
            {
                relRow = atBlock(curr->blk, bi).row;
                relCol = atBlock(curr->blk, bi).col;
            }
            if (numLeftCellsInBlk > 1 && relRow != atBlock(curr->blk, bi).row) relRow = -1;
            if (numLeftCellsInBlk > 1 && relCol != atBlock(curr->blk, bi).col) relCol = -1;
        }
    }
    for (Cell& nextC : *this)
    {
        //update cand list if we have an intersecting color pair
        if (nextC.row != curr->row && nextC.col != curr->col && nextC.pairColor == nextColor)
        {
            if (at(nextC.row, curr->col).candidates.remove(candPair) | at(curr->row, nextC.col).candidates.remove(candPair))
            {
                if (print_step) appendSolvStep(cell.row, cell.col, "Colored pair: Removed " + candPair.to_string() + " in " + at(nextC.row, curr->col).cord2str() + " or " + at(curr->row, nextC.col).cord2str());
                return true;
            }
        }
        //search for a either a row-wise or column-wise intersection between two same-colored cells ('cell' and 'curr') and a naked pair that has one candidate of 'candPair' in common
        if (cell.row != curr->row && cell.col != curr->col && cell.pairColor == color)
        {
            if (nextC.row != curr->row && nextC.row != cell.row && nextC.col == curr->col && nextC.lc() == 2)
            {
                CandSet t0 = nextC.candidates;
                CandSet t1 = at(nextC.row, cell.col).candidates;
                if (t0 == t1 && (t0 && candPair).size() == 1)
                {
                    curr->candidates.remove(t0 && candPair);
                    cell.candidates.remove(t0 && candPair);
                    if (print_step) appendSolvStep(curr->row, curr->col, "Two same-colored cells " + curr->cord2str() + " and " + cell.cord2str() + " share a single cand with Naked pair in row " + to_string(nextC.row));
                    return true;
                }
            }
            if (nextC.row == curr->row && nextC.col != curr->col && nextC.col != cell.col && nextC.lc() == 2)
            {
                CandSet t0 = nextC.candidates;
                CandSet t1 = at(cell.row, nextC.col).candidates;
                if (t0 == t1 && (t0 && candPair).size() == 1)
                {
                    curr->candidates.remove(t0 && candPair);
                    cell.candidates.remove(t0 && candPair);
                    if (print_step) appendSolvStep(curr->row, curr->col, "Two same-colored cells " + curr->cord2str() + " and " + cell.cord2str() + " share a single cand with Naked pair in col " + to_string(nextC.col));
                    return true;
                }
            }
        }
        //search for an intersecting color pair with 'cell' and locked color pair 'nextC' that is induced by 'curr' in either row-within-block or column-within-block scenario
        if (nextC.blk != curr->blk && color != cell.pairColor)
        {
            int rStartPos = at(nextC.rowBlkPos, nextC.col).blkidx;
            int cStartPos = at(nextC.row, nextC.colBlkPos).blkidx;
            vector<int> exclIdx = {rStartPos, rStartPos + 3, rStartPos + 6, cStartPos, cStartPos + 1, cStartPos + 2};
            int numComCandsSubrow = (collectCands(nextC, 'r') && candPair).size();
            int numComCandsSubcol = (collectCands(nextC, 'c') && candPair).size();
            int numComCandsBlk    = (collectCands(nextC, 'B', exclIdx) && candPair).size();
            if (nextC.row == curr->row && nextC.col != cell.col && curr->blk / 3 != cell.blk / 3 && numComCandsSubcol == 2 && numComCandsBlk == 0)
            {
                if (at(cell.row, nextC.col).candidates.remove(candPair))
                {
                    if (print_step) appendSolvStep(cell.row, nextC.col, "Locked color pair in column " + to_string(nextC.col) + " induced by cell " + curr->cord2str() + " intersects opposite color in cell " + cell.cord2str());
                    return true;
                }
            }
            if (nextC.col == curr->col && nextC.row != cell.row && curr->blk % 3 != cell.blk % 3 && numComCandsSubrow == 2 && numComCandsBlk == 0)
            {
                if (at(nextC.row, cell.col).candidates.remove(candPair))
                {
                    if (print_step) appendSolvStep(nextC.row, cell.col, "Locked color pair in row " + to_string(nextC.row) + " induced by cell " + curr->cord2str() + " intersects opposite color in cell " + cell.cord2str());
                    return true;
                }
            }
        }
        //recursive calls
        if (nextC.pairColor != -1 || nextC.candidates != candPair)
        {
            continue;
        }
        if (nextC.row == curr->row && nextC.blk != curr->blk)
        {
            return checkForIntersectingColorPairs(cell, print_step, &nextC, nextColor);
        }
        if (nextC.col == curr->col && nextC.blk != curr->blk)
        {
            return checkForIntersectingColorPairs(cell, print_step, &nextC, nextColor);
        }
        if (nextC.blk == curr->blk)
        {
            return checkForIntersectingColorPairs(cell, print_step, &nextC, nextColor);
        }
        if (numLeftCellsInBlk > 0 && relCol > -1 && nextC.col == relCol && nextC.blk != curr->blk)
        {
            return checkForIntersectingColorPairs(cell, print_step, &nextC, color);
        }
        if (numLeftCellsInBlk > 0 && relRow > -1 && nextC.row == relRow && nextC.blk != curr->blk)
        {
            return checkForIntersectingColorPairs(cell, print_step, &nextC, color);
        }
    }
    return false;
}

bool Solver::applyStrategies(Board& quiz, int numIterations, bool print_steps)
{
    //copy from given board
    (Board&)*this = quiz;
    //fill each cell with its candidates
    fillCands();
    //try to solve
    int it_count = 0;
    bool resolvable = true;
    bool solved = false;
    while (resolvable && !solved && (it_count <= numIterations))
    {
        resolvable = false;
        for (Cell& cell : *this)
        {
            if (!cell.isGap())
            {
                continue;
            }
            bool tryNext = true;
            if (tryNext) tryNext = !checkCellForNakedSingle(cell, print_steps);
            if (tryNext) tryNext = !checkCellForHiddenSingle(cell, print_steps);
            if (tryNext) tryNext = !checkCellForNakedTuple(cell, print_steps);
            if (tryNext) tryNext = !checkCellForHiddenTuple(cell, print_steps);
            if (tryNext) tryNext = !checkCellForLockedCandsInBlocks(cell, print_steps);
            if (tryNext) tryNext = !checkCellForXWing(cell, print_steps);
            if (tryNext) tryNext = !checkCellForXYWing(cell, print_steps);
            if (tryNext) tryNext = !checkForIntersectingColorPairs(cell, print_steps);
            if (!tryNext && isValid())
            {
                resolvable = true;
            }
            else
            {
                if (!tryNext) return false; //quiz is invalid
            }
        }
        solved = resolvable ? isSolved() : false;
        it_count++;
    }
    return solved;
}
    
bool Solver::solve(Board& quiz, int numIterations)
{
    //reset Latex code and try to solve
    latexCode = "";
    bool bIsSolved = applyStrategies(quiz, numIterations, true);
    //forcing chain
    if (!bIsSolved)
    {
        Board bTry = (Board&)*this;
        for (Cell& cell : *this)
        {
            if (cell.lc() != 2)
            {
                continue;
            }
            const int rmCand1 = cell.candidates.getCand(0);
            const int rmCand2 = cell.candidates.getCand(1);
            //check both options
            bTry.at(cell.row, cell.col).val = rmCand1;
            bool bSolved1 = applyStrategies(bTry, numIterations, false);
            bool bValid1 = isValid();
            bTry.at(cell.row, cell.col).val = rmCand2;
            bool bSolved2 = applyStrategies(bTry, numIterations, false);
            bool bValid2 = isValid();
            //restore initial board
            bTry.at(cell.row, cell.col).val = 0;
            (Board&)*this = bTry;
            //successful forcing chain?
            if (bSolved1 && !bValid2)
            {
                cell.candidates.erase(rmCand2);
                appendSolvStep(cell.row, cell.col, "Forcing chain: Second candidate " + to_string(rmCand2) + " leads to a contradiction within board");
                bTry.at(cell.row, cell.col).val = rmCand1;
                return applyStrategies(bTry, numIterations); //is going to return true
            }
            if (bSolved2 && !bValid1)
            {
                cell.candidates.erase(rmCand1);
                appendSolvStep(cell.row, cell.col, "Forcing chain: Second candidate " + to_string(rmCand1) + " leads to a contradiction within board");
                bTry.at(cell.row, cell.col).val = rmCand2;
                return applyStrategies(bTry, numIterations); //is going to return true
            }
        }
    }
    return bIsSolved;
}