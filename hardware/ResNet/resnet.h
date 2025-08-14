#include <hls_stream.h>
#include <ap_axi_sdata.h>
#include "weight1.h"
#include "weight2.h"
#include "weight3.h"
#include "weight4.h"

typedef ap_axis<32, 0, 0, 0> AP_AXIS;
typedef hls::stream<AP_AXIS> AXI_STREAM;

#define T 93
#define NU 13
#define NY 10

#define filter1 64
#define filter2 128
#define filter3 128
#define kernelx 8
#define kernely 5
#define kernelz 3
#define kernelsy 1

float input_scale = 3.966705629287495e-06;
float mu1x = 0.1;
float mu1y = 0.2;
float mu1z = 0.3;
float mu1sy = 0.4;
float mu2x = 0.1;
float mu2y = 0.2;
float mu2z = 0.3;
float mu2sy = 0.4;
float mu3x = 0.1;
float mu3y = 0.2;
float mu3z = 0.3;
float mu3sy = 0.4;
float sigeps1x = 0.1;
float sigeps1y = 0.2;
float sigeps1z = 0.3;
float sigeps1sy = 0.4;
float sigeps2x = 0.1;
float sigeps2y = 0.2;
float sigeps2z = 0.3;
float sigeps2sy = 0.4;
float sigeps3x = 0.1;
float sigeps3y = 0.2;
float sigeps3z = 0.3;
float sigeps3sy = 0.4;
