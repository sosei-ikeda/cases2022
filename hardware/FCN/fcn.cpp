#include "fcn.h"

void FCN(AXI_STREAM &in_strm, AXI_STREAM &out_strm) {
#pragma HLS INTERFACE s_axilite port=return bundle=CONTROL_BUS
#pragma HLS INTERFACE axis port=in_strm
#pragma HLS INTERFACE axis port=out_strm
    int U[T][NU];
    float J[T][NU];
    float X1[T][filter1];
    float X2[T][filter2];
    float X3[T][filter3];
    float X4[T];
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
        for(int j=0; j<kernel1-1; j++){
            X1[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<NU; l++){
                    X1[j][i] += W1[i][kernel1-j+k][l] * J[k][l];
                }
            }
        }
        for(int j=0; j<T-kernel1+1; j++){
            X1[kernel1-1+j][i] = 0;
            for(int k=0; k<kernel1; k++){
                for(int l=0; l<NU; l++){
                    X1[kernel1-1+j][i] += W1[i][k][l] * J[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            X1[j][i] += b1[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            X1[i][j] = (X1[i][j]-mu1)/sigeps1;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            if(X1[i][j]<=0){
                X1[i][j] = 0;
            }
        }
    }

    for(int i=0; i<filter2; i++){
        for(int j=0; j<kernel2-1; j++){
            X2[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter1; l++){
                    X2[j][i] += W2[i][kernel2-j+k][l] * X1[k][l];
                }
            }
        }
        for(int j=0; j<T-kernel2+1; j++){
            X2[kernel2-1+j][i] = 0;
            for(int k=0; k<kernel2; k++){
                for(int l=0; l<filter1; l++){
                    X2[kernel2-1+j][i] += W2[i][k][l] * X1[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            X2[j][i] += b2[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            X2[i][j] = (X2[i][j]-mu2)/sigeps2;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            if(X2[i][j]<=0){
                X2[i][j] = 0;
            }
        }
    }

    for(int i=0; i<filter3; i++){
        for(int j=0; j<kernel3-1; j++){
            X3[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter2; l++){
                    X3[j][i] += W3[i][kernel3-j+k][l] * X2[k][l];
                }
            }
        }
        for(int j=0; j<T-kernel3+1; j++){
            X3[kernel3-1+j][i] = 0;
            for(int k=0; k<kernel3; k++){
                for(int l=0; l<filter2; l++){
                    X3[kernel3-1+j][i] += W3[i][k][l] * X2[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            X3[j][i] += b3[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            X3[i][j] = (X3[i][j]-mu3)/sigeps3;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            if(X3[i][j]<=0){
                X3[i][j] = 0;
            }
        }
    }

    for(int i=0; i<T; i++){
        X4[i] = 0;
        for(int j=0; j<filter3; j++){
            X4[i] += X3[i][j]/filter3;
        }
    }

    for(int i=0; i<NY; i++){
        Y[i] = 0;
        for(int j=0; j<T; j++){
            Y[i] += W4[i][j]*X4[j];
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