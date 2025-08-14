#include "mlp.h"

void MLP(AXI_STREAM &in_strm, AXI_STREAM &out_strm) {
#pragma HLS INTERFACE s_axilite port=return bundle=CONTROL_BUS
#pragma HLS INTERFACE axis port=in_strm
#pragma HLS INTERFACE axis port=out_strm
    int U[T*NU];
    float J[T*NU];
    float X1[hidden];
    float X2[hidden];
    float X3[hidden];
    float Y[NY];

    int y = 0;
    float y_max;

    AP_AXIS pix;
    for(int p=0; p<T; p++){
        for(int q=0; q<NU; q++){
            pix = in_strm.read();
            U[p*NU+q] = pix.data;
        }
    }

    for(int i=0; i<T*NU; i++){
        J[i] = input_scale*U[i];
    }

    for(int i=0; i<T*NU; i++){
        J[i] = J[i]*do1;
    }

    for(int i=0; i<hidden; i++){
        X1[i] = 0;
        for(int j=0; j<T*NU; j++) {
            X1[i] += W1[j][i] * J[j];
        }
        X1[i] += b1[i];
    }

    for(int i=0; i<hidden; i++){
        if(X1[i]<=0){
            X1[i] = 0;
        }
    }

    for(int i=0; i<hidden; i++){
        X1[i] = X1[i]*do2;
    }

    for(int i=0; i<hidden; i++){
        X2[i] = 0;
        for(int j=0; j<hidden; j++){
            X2[i] += W2[j][i]*X1[j];
        }
        X2[i] += b2[i];
    }

    for(int i=0; i<hidden; i++){
        if(X2[i]<=0){
            X2[i] = 0;
        }
    }

    for(int i=0; i<hidden; i++){
        X2[i] = X2[i]*do3;
    }

    for(int i=0; i<hidden; i++){
        X3[i] = 0;
        for(int j=0; j<hidden; j++){
            X3[i] += W3[j][i]*X2[j];
        }
        X3[i] += b3[i];
    }

    for(int i=0; i<hidden; i++){
        if(X3[i]<=0){
            X3[i] = 0;
        }
    }

    for(int i=0; i<hidden; i++){
        X3[i] = X3[i]*do4;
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