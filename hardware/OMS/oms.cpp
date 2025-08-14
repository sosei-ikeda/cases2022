#include <math.h>

#define NU 13
#define NX 50
#define T 50
#define lambda 1

void OMS() {
    float UX[NU][NX+1];
    float XX[NX+1][NX+1];
    float INV[NX+1][NX+1];
    float R[NU*(NX+1)];

    for(int i=0; i<NU; i++) {
        for(int j=0; j<NX+1; j++) {
            UX[i][j] = 0;
        }
    }
    for(int i=0; i<NX+1; i++) {
        for(int j=0; j<NX+1; j++) {
            XX[i][j] = 0;
            INV[i][j] = 0;
        }
    }
    for(int i=0; i<NU*(NX+1); i++) {
        R[i] = 0;
    }

    for (int t=0; t<T; t++) {
        float X_0[NX];
        float U_1[NU];
        for (int i=0; i<NX; i++) {
            for (int j=0; j<NX; j++) {
                XX[i][j] += X_0[i]*X_0[j];
            }
            XX[i][NX] += X_0[i];
        }
        for (int j=0; j<NX; j++) {
            XX[NX][j] += X_0[j];
        }
        XX[NX][NX] += 1;

        for (int i=0; i<NU; i++) {
            for (int j=0; j<NX; j++) {
                UX[i][j] += U_1[i]*X_0[j];
            }
            UX[i][NX] += U_1[i];
        }
    }

    float sweep[NX+1][(NX+1)*2];
    int i;
    int j;
    int k;
    float a;

    for (i=0; i<(NX+1); i++) {
        for (j=0; j<(NX+1); j++) {
            sweep[i][j] = XX[i][j]+lambda*((i==j)?1:0);
            sweep[i][(NX+1)+j] = (i==j)?1:0;
        }
    }

    for (k=0; k<(NX+1); k++) {
        float max = fabs(sweep[k][k]);
        int max_i = k;

        for (i=k+1; i<(NX+1); i++) {
            if (fabs(sweep[i][k]) > max) {
                max = fabs(sweep[i][k]);
                max_i = i;
            }
        }

        if (k != max_i) {
            for (j=0; j<(NX+1)*2; j++) {
                float tmp = sweep[max_i][j];
                sweep[max_i][j] = sweep[k][j];
                sweep[k][j] = tmp;
            }
        }

        a = 1/sweep[k][k];

        for (j=0; j<(NX+1)*2; j++) {
            sweep[k][j] *= a;
        }

        for (i=0; i<(NX*1); i++) {
            if (i == k) {
                continue;
            }
            a = -sweep[i][k];
            for (j=0; j<(NX+1)*2; j++) {
                sweep[i][j] += sweep[k][j] * a;
            }
        }
    }

    for (i=0; i<(NX+1); i++) {
        for (j=0; j<(NX+1); j++) {
            INV[i][j] = sweep[i][(NX+1)+j];
        }
    }

    for (int i=0; i<NU; i++) {
        for (int j=0; j<NX+1; j++) {
            for (int k=0; k<NX+1; k++)
                R[i*(NX+1)+j] += UX[i][k] * INV[k][j];
        }
    }
}
