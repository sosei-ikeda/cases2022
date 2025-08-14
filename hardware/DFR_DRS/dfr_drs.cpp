#include "dfr_drs.h"

void DFR(AXI_STREAM &in_strm, AXI_STREAM &out_strm) {
#pragma HLS INTERFACE s_axilite port=return bundle=CONTROL_BUS
#pragma HLS INTERFACE axis port=in_strm
#pragma HLS INTERFACE axis port=out_strm
    int U[T][NU+1];
    float J[NX];
    static float X_0[NX];
    static float X_1[NX];
    float Y_temp[NY];
    float Y[NY];

    float temp;
    int y = 0;
    float y_max;

    AP_AXIS pix;
    for(int p=0; p<T; p++){
        for(int q=0; q<NU+1; q++){
            pix = in_strm.read();
            U[p][q] = pix.data;
        }
    }

    for(int i=0; i<NX; i++){
        X_0[i] = 0;
    }
    for(int i=0; i<NX; i++){
        X_1[i] = 0;
    }
    for(int i=0; i<NY; i++){
        Y[i] = 0;
    }

    int t = 0;
    while(1){
        for(int i=0; i<NX; i++){
            J[i] = 0;
            for(int j=0; j<NU; j++){
                J[i] += M[i][j]*U[t][j];
            }
        }

        temp = X_0[0]+J[0];
        X_1[0] = X_0[NX-1]*E+E_ETA*temp/(1+temp*temp);
        for(int i=1; i<NX; i++){
            temp = X_0[i]+J[i];
            X_1[i] = X_1[i-1]*E+E_ETA*temp/(1+temp*temp);
        }

        for(int i=0; i<NY; i++){
            Y_temp[i] = 0;
            for(int j=0; j<NX; j++){
                Y_temp[i] += W[i][j]*X_1[j];
            }
            Y_temp[i] += W[i][NX];
        }

        y_max = Y_temp[0];
        for(int i=1; i<NY; i++){
            if(Y_temp[i]>y_max){
                y = i;
                y_max = Y_temp[i];
            }
        }
        Y[y] += 1;

        for(int i=0; i<NX; i++){
            X_0[i] = X_1[i];
        }

        if (U[t][NU] == 1) break;
        t++;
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
