#include <hls_stream.h>
#include <ap_axi_sdata.h>
#include "weight1.h"
#include "weight2.h"
#include "weight3.h"
#include "weight4.h"
#include "weight5.h"

typedef ap_axis<32, 0, 0, 0> AP_AXIS;
typedef hls::stream<AP_AXIS> AXI_STREAM;

#define T 93
#define NU 13
#define NY 10

#define filter1 128
#define filter2 256
#define filter3 512
#define kernel1 5
#define kernel2 11
#define kernel3 21

float input_scale = 3.966705629287495e-06;

float mu1 = 0.1;
float mu2 = 0.2;
float mu3 = 0.3;
float mu4 = 0.3;
float sigeps1 = 0.1;
float sigeps2 = 0.2;
float sigeps3 = 0.3;
float sigeps4 = 0.3;

float alpha1 = 0.01;
float alpha2 = 0.01;
float alpha3 = 0.01;

float do1 = 0.8;
float do2 = 0.8;
float do3 = 0.8;