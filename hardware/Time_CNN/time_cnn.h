#include <hls_stream.h>
#include <ap_axi_sdata.h>
#include "weight1.h"
#include "weight2.h"
#include "weight3.h"

typedef ap_axis<32, 0, 0, 0> AP_AXIS;
typedef hls::stream<AP_AXIS> AXI_STREAM;

#define T 93
#define NU 13
#define NY 10

#define filter1 6
#define filter2 12
#define kernel1 7
#define kernel2 7

float input_scale = 3.966705629287495e-06;