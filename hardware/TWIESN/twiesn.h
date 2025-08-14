#include <hls_stream.h>
#include <ap_axi_sdata.h>
#include "weight.h"

typedef ap_axis<32, 0, 0, 0> AP_AXIS;
typedef hls::stream<AP_AXIS> AXI_STREAM;

#define T 93
#define NU 13
#define NX 100
#define NY 10
#define ALPHA 0.1
float input_scale = 3.966705629287495e-06;