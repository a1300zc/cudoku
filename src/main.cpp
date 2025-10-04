#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include "../include/cudoku.h"
using namespace std;
using namespace std::chrono;

int main(int argc,char* argv[]){
    if(argc<3){cout<<"Usage:\n  "<<argv[0]<<" --solve \"puzzle_string\"\n  "<<argv[0]<<" --solve -f filename.txt\n";return 1;}
    vector<vector<int>> grid(9,vector<int>(9,0));
    string option=argv[1];
    if(option=="--solve"){
        string input=argv[2];
        if(input=="-f"){
            if(argc<4){cout<<"Provide a file name.\n";return 1;}
            string filename=argv[3];ifstream fin(filename);if(!fin){cout<<"Failed to open file\n";return 1;}
            string line,all; while(getline(fin,line)) all+=line; fin.close();
            all.erase(remove_if(all.begin(),all.end(),[](char c){return !isdigit(c);}),all.end());
            if(all.size()!=81){cout<<"File must contain exactly 81 digits\n";return 1;}
            for(int i=0;i<81;i++) grid[i/9][i%9]=all[i]-'0';
        }else{
            input.erase(remove_if(input.begin(),input.end(),[](char c){return !isdigit(c);}),input.end());
            if(input.size()!=81){cout<<"Invalid puzzle string length.\n";return 1;}
            for(int i=0;i<81;i++) grid[i/9][i%9]=input[i]-'0';
        }
    }else{cout<<"Unknown option\n";return 1;}
    Cudoku solver(grid);
    auto start=high_resolution_clock::now();
    solver.solve();
    auto end=high_resolution_clock::now();
    cout<<"Solved in "<<duration_cast<microseconds>(end-start).count()<<" microseconds\n";
    solver.print();
    return 0;
}
