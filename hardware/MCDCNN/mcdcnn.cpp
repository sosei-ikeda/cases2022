#include "mcdcnn.h"

void MCDCNN(AXI_STREAM &in_strm, AXI_STREAM &out_strm) {
#pragma HLS INTERFACE s_axilite port=return bundle=CONTROL_BUS
#pragma HLS INTERFACE axis port=in_strm
#pragma HLS INTERFACE axis port=out_strm
    int U[T][NU];
    float J[T][NU];
    float X1[NU][T-kernel1+1][filter1];
    float OUT1[NU][T-kernel1+1][filter1/2];
    float X2[NU][T-kernel1-kernel2+2][filter2];
    float OUT2[NU][T-kernel1-kernel2+2][filter2/2];
    float X3[hidden];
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

    for(int i=0; i<NU; i++){
        for(int j=0; j<filter1; j++){
            for(int k=0; k<T-kernel1+1; k++){
                X1[i][k][j] = 0;
                for(int l=0; l<kernel1; l++){
                    X1[i][k][j] += W1[i][j][l] * J[k+l][i];
                }
            }
            for(int k=0; k<T-kernel1+1; k++){
                X1[i][k][j] += b1[i][j];
            }
        }
    }

    for(int i=0; i<NU; i++){
        for(int j=0; j<filter1; j++){
            for(int k=0; k<T-kernel1+1; k++){
                if(X1[i][j][k]<=0) {
                    X1[i][j][k] = 0;
                }
            }
        }
    }

    for(int i=0; i<NU; i++) {
        for (int j=0; j<T-kernel1+1; j++) {
            for (int k=0; k<filter1/2; k++) {
                if (X1[i][j][2*k] >= X1[i][j][2*k+1]) {
                    OUT1[i][j][k] = X1[i][j][2*k];
                }
                else {
                    OUT1[i][j][k] = X1[i][j][2*k+1];
                }
            }
        }
    }

    for(int i=0; i<NU; i++){
        for(int j=0; j<filter2; j++){
            for(int k=0; k<T-kernel1-kernel2+2; k++){
                X2[i][k][j] = 0;
                for(int l=0; l<filter1/2; l++){
                    for(int m=0; m<kernel2; m++){
                        X2[i][k][j] += W2[i][j][m][l] * OUT1[i][k+m][l];
                    }
                }
            }
            for(int k=0; k<T-kernel1-kernel2+2; k++){
                X2[i][k][j] += b2[i][j];
            }
        }
    }

    for(int i=0; i<NU; i++){
        for(int j=0; j<filter2; j++){
            for(int k=0; k<T-kernel1-kernel2+2; k++){
                if(X2[i][j][k]<=0) {
                    X2[i][j][k] = 0;
                }
            }
        }
    }

    for(int i=0; i<NU; i++) {
        for (int j=0; j<T-kernel1-kernel2+2; j++) {
            for (int k=0; k<filter2/2; k++) {
                if (X2[i][j][2*k] >= X2[i][j][2*k+1]) {
                    OUT2[i][j][k] = X2[i][j][2*k];
                }
                else {
                    OUT2[i][j][k] = X2[i][j][2*k+1];
                }
            }
        }
    }

    for(int i=0; i<hidden; i++){
        X3[i] = 0;
        for(int j=0; j<NU; j++) {
            for (int k=0; k<T-kernel1-kernel2+2; k++) {
                for (int l=0; l<filter2/2; l++) {
                    X3[i] += W3[i][j+NU*k+NU*(T-kernel1-kernel2+2)*l]*OUT2[j][k][l];
                }
            }
        }
        X3[i] += b3[i];
    }

    for(int i=0; i<NY; i++){
        Y[i] = 0;
        for(int j=0; j<hidden; j++){
            Y[i] += W4[j][i]*X3[j];
        }
        Y[i] += b4[i];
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