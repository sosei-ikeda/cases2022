#include "time_cnn.h"

void Time_CNN(AXI_STREAM &in_strm, AXI_STREAM &out_strm) {
#pragma HLS INTERFACE s_axilite port=return bundle=CONTROL_BUS
#pragma HLS INTERFACE axis port=in_strm
#pragma HLS INTERFACE axis port=out_strm
    int U[T][NU];
    float J[T][NU];
    float X1[T-kernel1+1][filter1];
    float OUT1[T-kernel1+1][filter1/3];
    float X2[T-kernel1-kernel2+2][filter2];
    float OUT2[T-kernel1-kernel2+2][filter2/3];
    float Y[NY];

    int y = 0;
    float y_max;

    AP_AXIS pix;
    for(int p=0; p<T; p++){
        for(int q=0; q<NU; q++){
            pix = in_strm.read();
            U[p][q] = pix.data;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<NU; j++)
            J[i][j] = input_scale*U[i][j];
    }

    for(int i=0; i<filter1; i++){
        for(int j=0; j<T-kernel1+1; j++){
            X1[j][i] = 0;
            for(int k=0; k<kernel1; k++){
                for(int l=0; l<NU; l++){
                    X1[j][i] += W1[i][k][l] * J[j+k][l];
                }
            }
        }
        for(int j=0; j<T-kernel1+1; j++){
            X1[j][i] += b1[i];
        }
    }

    for(int i=0; i<filter1; i++){
        for(int j=0; j<T-kernel1+1; j++){
            float temp_main = 1;
            int temp_fact = 1;
            float temp_pow = 1;
            for(int k=1; k<=10; k++){
                temp_fact = temp_fact * k;
                temp_pow = temp_pow * (-X1[j][i]);
                temp_main += temp_pow/temp_fact;
            }
            X1[j][i] = 1/(1+temp_main);
        }
    }


    for (int i=0; i<T-kernel1+1; i++) {
        for (int j=0; j<filter1/3; j++) {
            OUT1[i][j] = 0;
            for (int k=0; k<3; k++) {
                OUT1[i][j] += X1[i][3*j+k];
            }
        }
    }

    for(int i=0; i<filter2; i++){
        for(int j=0; j<T-kernel1-kernel2+2; j++){
            X2[j][i] = 0;
            for(int k=0; k<kernel2; k++){
                for(int l=0; l<filter1/3; l++){
                    X2[j][i] += W2[i][k][l] * OUT1[j+k][l];
                }
            }
        }
        for(int j=0; j<T-kernel1-kernel2+2; j++){
            X2[j][i] += b2[i];
        }
    }

    for(int i=0; i<filter2; i++){
        for(int j=0; j<T-kernel1-kernel2+2; j++){
            float temp_main = 1;
            int temp_fact = 1;
            float temp_pow = 1;
            for(int k=1; k<=10; k++){
                temp_fact = temp_fact * k;
                temp_pow = temp_pow * (-X2[j][i]);
                temp_main += temp_pow/temp_fact;
            }
            X2[j][i] = 1/(1+temp_main);
        }
    }


    for (int i=0; i<T-kernel1-kernel2+2; i++) {
        for (int j=0; j<filter2/3; j++) {
            OUT2[i][j] = 0;
            for (int k=0; k<3; k++) {
                OUT2[i][j] += X2[i][3*j+k];
            }
        }
    }

    for(int i=0; i<NY; i++){
        Y[i] = 0;
        for(int j=0; j<T-kernel1-kernel2+2; j++){
            for(int k=0; k<filter2/3; k++){
                Y[i] += W3[j*(filter2/3)+k][i]*OUT2[j][k];
            }
        }
        Y[i] += b3[i];
    }

    y_max = Y[0];
    for(int i=1; i<NY; i++){
        if(Y[i]>y_max){
            y = i;
            y_max = Y[i];
        }
    }

    AP_AXIS val;
    val.data = y;
    val.keep = pix.keep;
    val.strb = pix.strb;
    val.last = 1;

    out_strm << val;
}