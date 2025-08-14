#include "twiesn.h"

void TWIESN(AXI_STREAM &in_strm, AXI_STREAM &out_strm) {
#pragma HLS INTERFACE s_axilite port=return bundle=CONTROL_BUS
#pragma HLS INTERFACE axis port=in_strm
#pragma HLS INTERFACE axis port=out_strm
    int U[T][NU];
    float J[T][NU];

    float X_0[NX];
    float X_1[NX];
    float R[T][NU+NX];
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
        for(int j=0; j<NU; j++){
            J[i][j] = input_scale*U[i][j];
            R[i][j] = J[i][j];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<NX; j++){
            X_1[j] = 0;
            for(int k=0; k<NU; k++){
                X_1[j] += Win[j][k] * U[i][k];
            }
            for(int k=0; k<NX; k++){
                X_1[j] += W[j][k] * X_0[k];
            }
            if(X_1[j]<-1){
                X_1[j] = -1;
            }
            else if(X_1[j]>1){
                X_1[j] = 1;
            }
            X_1[j] = (1-ALPHA)*X_0[j]+ALPHA*X_1[j];
            R[i][NU+j] = X_1[j];
        }
        for(int j=0; j<NX; j++) {
            X_0[j] = X_1[j];
        }
    }


    for(int i=0; i<NY; i++){
        Y[i] = 0;
        for(int j=0; j<T; j++){
            for(int k=0; k<NU+NX; k++){
                Y[i] += Wout[i][j+T*k]*R[j][k];
            }
        }
        Y[i] += bout[i];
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
