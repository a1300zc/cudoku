#include "cudoku.h"
#include <iostream>
using namespace std;

Cudoku::Cudoku(const vector<vector<int>>& board){
    for(int i=0;i<9;i++)
        for(int j=0;j<9;j++)
            grid[i][j]=board[i][j];
    for(int i=0;i<9;i++) rowMask[i]=colMask[i]=blockMask[i]=0;
    for(int i=0;i<9;i++)
        for(int j=0;j<9;j++)
            if(grid[i][j]){
                int b=1<<(grid[i][j]-1);
                rowMask[i]|=b; colMask[j]|=b; blockMask[getBlock(i,j)]|=b;
            }
}

bool Cudoku::solveSudoku(){
    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            if(grid[i][j]==0){
                int blk=getBlock(i,j);
                int avail = ~(rowMask[i]|colMask[j]|blockMask[blk]) & 0x1FF;
                while(avail){
                    int bit = avail & -avail;
                    int n = __builtin_ctz(bit)+1;
                    grid[i][j]=n;
                    rowMask[i]|=bit; colMask[j]|=bit; blockMask[blk]|=bit;
                    if(solveSudoku()) return true;
                    grid[i][j]=0;
                    rowMask[i]^=bit; colMask[j]^=bit; blockMask[blk]^=bit;
                    avail &= avail-1;
                }
                return false;
            }
        }
    }
    return true;
}

void Cudoku::solve(){solveSudoku();}
void Cudoku::print(){for(int i=0;i<9;i++){for(int j=0;j<9;j++)cout<<grid[i][j]<<" ";cout<<endl;}}
