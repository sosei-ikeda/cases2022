#define NX 50
#define T 50

void DPRR() {
    float R[NX*(NX+1)];

    for(int i=0; i<NX*(NX+1); i++) {
        R[i] = 0;
    }

    for (int t=0; t<T; t++) {
        float X_0[NX];
        float X_1[NX];
        for (int i=0; i<NX; i++) {
            for (int j=0; j<NX; j++) {
                R[i*(NX+1)+j] += X_1[i]*X_0[j];
            }
            R[i*(NX+1)+NX] += X_1[i];
        }
    }
}
