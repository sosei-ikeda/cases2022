#include "encoder.h"

void Encoder(AXI_STREAM &in_strm, AXI_STREAM &out_strm) {
#pragma HLS INTERFACE s_axilite port=return bundle=CONTROL_BUS
#pragma HLS INTERFACE axis port=in_strm
#pragma HLS INTERFACE axis port=out_strm
    int U[T][NU];
    float J[T][NU];
    float X1[T][filter1];
    float OUT1[T][filter1/2];
    float X2[T][filter2];
    float OUT2[T][filter2/2];
    float X3[T][filter3];
    float X4[T][filter3/2];
    float X5[T][filter3/2];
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

//    Block1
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
                X1[i][j] = alpha1*X1[i][j];
            }
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            X1[i][j] = do1*X1[i][j];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1/2; j++){
            if(X1[i][2*j]>=X1[i][2*j+1]){
                OUT1[i][j] = X1[i][2*j];
            }
            else{
                OUT1[i][j] = X1[i][2*j+1];
            }
        }
    }

//    Block2
    for(int i=0; i<filter2; i++){
        for(int j=0; j<kernel2-1; j++){
            X2[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter1/2; l++){
                    X2[j][i] += W2[i][kernel2-j+k][l] * OUT1[k][l];
                }
            }
        }
        for(int j=0; j<T-kernel2+1; j++){
            X2[kernel2-1+j][i] = 0;
            for(int k=0; k<kernel2; k++){
                for(int l=0; l<filter1/2; l++){
                    X2[kernel2-1+j][i] += W2[i][k][l] * OUT1[j+k][l];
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
                X2[i][j] = alpha2*X2[i][j];
            }
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            X2[i][j] = do2*X2[i][j];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2/2; j++){
            if(X2[i][2*j]>=X2[i][2*j+1]){
                OUT2[i][j] = X2[i][2*j];
            }
            else{
                OUT2[i][j] = X2[i][2*j+1];
            }
        }
    }

//    Block3
    for(int i=0; i<filter3; i++){
        for(int j=0; j<kernel3-1; j++){
            X3[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter2/2; l++){
                    X3[j][i] += W3[i][kernel3-j+k][l] * OUT2[k][l];
                }
            }
        }
        for(int j=0; j<T-kernel3+1; j++){
            X3[kernel3-1+j][i] = 0;
            for(int k=0; k<kernel3; k++){
                for(int l=0; l<filter2/2; l++){
                    X3[kernel3-1+j][i] += W3[i][k][l] * OUT2[j+k][l];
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
                X3[i][j] = alpha3*X3[i][j];
            }
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            X3[i][j] = do3*X3[i][j];
        }
    }

    float c = 0;
    for(int i=0; i<T; i++){
        for(int j=0; j<filter3/2; j++){
            if(c < X3[i][j]){
                c = X3[i][j];
            }
        }
    }
    float temp_sum = 0;
    for(int i=0; i<T; i++){
        for(int j=0; j<filter3/2; j++){
            float temp_main = 1;
            int temp_fact = 1;
            float temp_pow = 1;
            for(int k=1; k<=10; k++){
                temp_fact = temp_fact * k;
                temp_pow = temp_pow * (X3[i][j]-c);
                temp_main += temp_pow/temp_fact;
            }
            X3[i][j] = temp_main;
            temp_sum += temp_main;
        }
    }
    for(int i=0; i<T; i++){
        for(int j=0; j<filter3/2; j++){
            X3[i][j] = X3[i][j]/temp_sum;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3/2; j++){
            X4[i][j] = X3[i][j]*X3[i][filter3/2+j];
        }
    }

//    Block4
    for(int i=0; i<T; i++){
        for(int j=0; j<filter3/2; j++){
            X5[i][j] = 0;
            for(int k=0; k<filter3/2; k++){
                X5[i][j] += W4[k][j]*X5[i][k];
            }
            X5[i][j] += b4[i][j];
        }
    }

    for(int i=0; i<NY; i++){
        Y[i] = 0;
        for(int j=0; j<T; j++){
            for(int k=0; k<filter3/2; k++){
                Y[i] += W5[i][j+k*T]*X5[j][k];
            }
        }
        Y[i] += b5[i];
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