#include "resnet.h"

void ResNet(AXI_STREAM &in_strm, AXI_STREAM &out_strm) {
#pragma HLS INTERFACE s_axilite port=return bundle=CONTROL_BUS
#pragma HLS INTERFACE axis port=in_strm
#pragma HLS INTERFACE axis port=out_strm
    int U[T][NU];
    float J[T][NU];

    float X1[T][filter1];
    float Y1[T][filter1];
    float Z1[T][filter1];
    float OUT1[T][filter1];

    float X2[T][filter2];
    float Y2[T][filter2];
    float Z2[T][filter2];
    float OUT2[T][filter2];

    float X3[T][filter3];
    float Y3[T][filter3];
    float Z3[T][filter3];
    float OUT3[T][filter3];

    float OUT4[T];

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

//    BLOCK1
    for(int i=0; i<filter1; i++){
        for(int j=0; j<kernelx-1; j++){
            X1[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<NU; l++){
                    X1[j][i] += W1x[i][kernelx-j+k][l] * J[k][l];
                }
            }
        }
        for(int j=0; j<T-kernelx+1; j++){
            X1[kernelx-1+j][i] = 0;
            for(int k=0; k<kernelx; k++){
                for(int l=0; l<NU; l++){
                    X1[kernelx-1+j][i] += W1x[i][k][l] * J[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            X1[j][i] += b1x[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            X1[i][j] = (X1[i][j]-mu1x)/sigeps1x;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            if(X1[i][j]<=0){
                X1[i][j] = 0;
            }
        }
    }

    for(int i=0; i<filter1; i++){
        for(int j=0; j<kernely-1; j++){
            Y1[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter1; l++){
                    Y1[j][i] += W1y[i][kernely-j+k][l] * X1[k][l];
                }
            }
        }
        for(int j=0; j<T-kernely+1; j++){
            Y1[kernely-1+j][i] = 0;
            for(int k=0; k<kernely; k++){
                for(int l=0; l<filter1; l++){
                    Y1[kernely-1+j][i] += W1y[i][k][l] * X1[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            Y1[j][i] += b1y[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            Y1[i][j] = (Y1[i][j]-mu1y)/sigeps1y;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            if(Y1[i][j]<=0){
                Y1[i][j] = 0;
            }
        }
    }

    for(int i=0; i<filter1; i++){
        for(int j=0; j<kernelz-1; j++){
            Z1[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter1; l++){
                    Z1[j][i] += W1z[i][kernelz-j+k][l] * Y1[k][l];
                }
            }
        }
        for(int j=0; j<T-kernelz+1; j++){
            Z1[kernelz-1+j][i] = 0;
            for(int k=0; k<kernelz; k++){
                for(int l=0; l<filter1; l++){
                    Z1[kernelz-1+j][i] += W1z[i][k][l] * Y1[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            Z1[j][i] += b1z[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            Z1[i][j] = (Z1[i][j]-mu1z)/sigeps1z;
        }
    }

    for(int i=0; i<filter1; i++){
        for(int j=0; j<kernelsy-1; j++){
            OUT1[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<NU; l++){
                    OUT1[j][i] += W1sy[i][kernelsy-j+k][l] * J[k][l];
                }
            }
        }
        for(int j=0; j<T-kernelsy+1; j++){
            OUT1[kernelsy-1+j][i] = 0;
            for(int k=0; k<kernelsy; k++){
                for(int l=0; l<NU; l++){
                    OUT1[kernelsy-1+j][i] += W1sy[i][k][l] * J[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            OUT1[j][i] += b1sy[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            OUT1[i][j] = (OUT1[i][j]-mu1sy)/sigeps1sy;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            OUT1[i][j] += Z1[i][j];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter1; j++){
            if(OUT1[i][j]<=0){
                OUT1[i][j] = 0;
            }
        }
    }

//    BLOCK2
    for(int i=0; i<filter2; i++){
        for(int j=0; j<kernelx-1; j++){
            X2[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter1; l++){
                    X2[j][i] += W2x[i][kernelx-j+k][l] * OUT1[k][l];
                }
            }
        }
        for(int j=0; j<T-kernelx+1; j++){
            X2[kernelx-1+j][i] = 0;
            for(int k=0; k<kernelx; k++){
                for(int l=0; l<filter1; l++){
                    X2[kernelx-1+j][i] += W2x[i][k][l] * OUT1[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            X2[j][i] += b2x[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            X2[i][j] = (X2[i][j]-mu2x)/sigeps2x;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            if(X2[i][j]<=0){
                X2[i][j] = 0;
            }
        }
    }

    for(int i=0; i<filter2; i++){
        for(int j=0; j<kernely-1; j++){
            Y2[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter2; l++){
                    Y2[j][i] += W2y[i][kernely-j+k][l] * X2[k][l];
                }
            }
        }
        for(int j=0; j<T-kernely+1; j++){
            Y2[kernely-1+j][i] = 0;
            for(int k=0; k<kernely; k++){
                for(int l=0; l<filter2; l++){
                    Y2[kernely-1+j][i] += W2y[i][k][l] * X2[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            Y2[j][i] += b2y[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            Y2[i][j] = (Y2[i][j]-mu2y)/sigeps2y;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            if(Y2[i][j]<=0){
                Y2[i][j] = 0;
            }
        }
    }

    for(int i=0; i<filter2; i++){
        for(int j=0; j<kernelz-1; j++){
            Z2[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter2; l++){
                    Z2[j][i] += W2z[i][kernelz-j+k][l] * Y2[k][l];
                }
            }
        }
        for(int j=0; j<T-kernelz+1; j++){
            Z2[kernelz-1+j][i] = 0;
            for(int k=0; k<kernelz; k++){
                for(int l=0; l<filter2; l++){
                    Z2[kernelz-1+j][i] += W2z[i][k][l] * Y2[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            Z2[j][i] += b2z[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            Z2[i][j] = (Z2[i][j]-mu2z)/sigeps2z;
        }
    }

    for(int i=0; i<filter2; i++){
        for(int j=0; j<kernelsy-1; j++){
            OUT2[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter1; l++){
                    OUT2[j][i] += W2sy[i][kernelsy-j+k][l] * OUT1[k][l];
                }
            }
        }
        for(int j=0; j<T-kernelsy+1; j++){
            OUT2[kernelsy-1+j][i] = 0;
            for(int k=0; k<kernelsy; k++){
                for(int l=0; l<filter1; l++){
                    OUT2[kernelsy-1+j][i] += W2sy[i][k][l] * OUT1[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            OUT2[j][i] += b2sy[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            OUT2[i][j] = (OUT2[i][j]-mu2sy)/sigeps2sy;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            OUT2[i][j] += Z2[i][j];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter2; j++){
            if(OUT2[i][j]<=0){
                OUT2[i][j] = 0;
            }
        }
    }

//    BLOCK3
    for(int i=0; i<filter3; i++){
        for(int j=0; j<kernelx-1; j++){
            X3[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter1; l++){
                    X3[j][i] += W3x[i][kernelx-j+k][l] * OUT2[k][l];
                }
            }
        }
        for(int j=0; j<T-kernelx+1; j++){
            X3[kernelx-1+j][i] = 0;
            for(int k=0; k<kernelx; k++){
                for(int l=0; l<filter2; l++){
                    X3[kernelx-1+j][i] += W3x[i][k][l] * OUT2[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            X3[j][i] += b3x[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            X3[i][j] = (X3[i][j]-mu3x)/sigeps3x;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            if(X3[i][j]<=0){
                X3[i][j] = 0;
            }
        }
    }

    for(int i=0; i<filter3; i++){
        for(int j=0; j<kernely-1; j++){
            Y3[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter3; l++){
                    Y3[j][i] += W3y[i][kernely-j+k][l] * X3[k][l];
                }
            }
        }
        for(int j=0; j<T-kernely+1; j++){
            Y3[kernely-1+j][i] = 0;
            for(int k=0; k<kernely; k++){
                for(int l=0; l<filter3; l++){
                    Y3[kernely-1+j][i] += W3y[i][k][l] * X3[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            Y3[j][i] += b3y[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            Y3[i][j] = (Y3[i][j]-mu3y)/sigeps3y;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            if(Y3[i][j]<=0){
                Y3[i][j] = 0;
            }
        }
    }

    for(int i=0; i<filter3; i++){
        for(int j=0; j<kernelz-1; j++){
            Z3[j][i] = 0;
            for(int k=0; k<j; k++){
                for(int l=0; l<filter3; l++){
                    Z3[j][i] += W3z[i][kernelz-j+k][l] * Y3[k][l];
                }
            }
        }
        for(int j=0; j<T-kernelz+1; j++){
            Z3[kernelz-1+j][i] = 0;
            for(int k=0; k<kernelz; k++){
                for(int l=0; l<filter3; l++){
                    Z3[kernelz-1+j][i] += W3z[i][k][l] * Y3[j+k][l];
                }
            }
        }
        for(int j=0; j<T; j++){
            Z3[j][i] += b3z[i];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            Z3[i][j] = (Z3[i][j]-mu3z)/sigeps3z;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            OUT3[i][j] = (OUT2[i][j]-mu2sy)/sigeps2sy;
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            OUT3[i][j] += Z3[i][j];
        }
    }

    for(int i=0; i<T; i++){
        for(int j=0; j<filter3; j++){
            if(OUT3[i][j]<=0){
                OUT3[i][j] = 0;
            }
        }
    }

//    FINAL

    for(int i=0; i<T; i++){
        OUT4[i] = 0;
        for(int j=0; j<filter3; j++){
            OUT4[i] += OUT3[i][j]/filter3;
        }
    }

    for(int i=0; i<NY; i++){
        Y[i] = 0;
        for(int j=0; j<T; j++){
            Y[i] += W4[i][j]*OUT4[j];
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