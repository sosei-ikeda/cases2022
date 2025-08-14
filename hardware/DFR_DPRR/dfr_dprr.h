#include <hls_stream.h>
#include <ap_axi_sdata.h>
#include "weight.h"

typedef ap_axis<32, 0, 0, 0> AP_AXIS;
typedef hls::stream<AP_AXIS> AXI_STREAM;

#define T 93
#define NU 13
#define NX 36
#define NY 10

float E = 0.74081822068171786606687377931782;
float E_ETA = 0.25918177931828213393312622068218;