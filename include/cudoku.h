#ifndef CUDOKU_H
#define CUDOKU_H
#pragma once
#include <vector>
using namespace std;
class Cudoku {
private:
    int grid[9][9], rowMask[9], colMask[9], blockMask[9];
    int getBlock(int r,int c){return (r/3)*3+c/3;}
    bool solveSudoku();
    bool isSafe(int r,int c,int n){int b=1<<(n-1);int blk=getBlock(r,c);return !(rowMask[r]&b||colMask[c]&b||blockMask[blk]&b);}
public:
    Cudoku(const vector<vector<int>>& board);
    void solve();
    void print();
};
#endif