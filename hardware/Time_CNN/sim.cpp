#include <iostream>
#include <fstream>
#include <string>
#include "sim.h"
#include "d.h"

void split_U(std::string str, char del, int arr[T][NU], int i) {
    int first = 0;
    int last = str.find_first_of(del);
    int j = 0;
    while (first < str.size()) {
        std::string subStr(str, first, last - first);
        arr[i][j] = ((int)stof(subStr));
        first = last + 1;
        last = str.find_first_of(del, first);
        if (last == std::string::npos) {
            last = str.size();
        }
        j++;
    }
}
void csv2arr_U(std::string filename, int arr[T][NU], int ignore_line_num = 0){
    std::ifstream reading_file;
    reading_file.open(filename, std::ios::in);
    if(!reading_file){
        std::cerr << "U is not found" << std::endl;
    }
    std::string reading_line_buffer;
    for(int line = 0; line < ignore_line_num; line++){
        getline(reading_file, reading_line_buffer);
        if(reading_file.eof()) break;
    }
    int i = 0;
    while(std::getline(reading_file, reading_line_buffer)){
        if(reading_line_buffer.size() == 0) break;
        split_U(reading_line_buffer, ',', arr, i);
        i++;
    }
}

void Time_CNN(AXI_STREAM &in_strm, AXI_STREAM &out_strm);

int main(){
    AXI_STREAM in_strm("in_strm");
    AXI_STREAM out_strm("out_strm");
    int U[T][NU];
    int correct = 0;
    int y;
    AP_AXIS pix;
    for(int i=0; i<TEST; i++) {
        if((i+1)%(TEST/10)==0){
            std::cout << (i+1) << "/" << TEST << std::endl;
        }
        csv2arr_U(dataset + "/U_"+std::to_string(i)+".csv", U);
        for(int p=0; p<T; p++){
            for(int q=0; q<NU; q++){
                pix.data = U[p][q];
                in_strm << pix;
            }
        }
        Time_CNN(in_strm, out_strm);
        y = out_strm.read().data;
        if (y == D[i]) {
            correct++;
        }
    }

    std::cout << "acc:" << ((float)correct/TEST) << std::endl;
}