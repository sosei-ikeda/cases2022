#include <hls_stream.h>
#include <ap_axi_sdata.h>

typedef ap_axis<32, 0, 0, 0> AP_AXIS;
typedef hls::stream<AP_AXIS> AXI_STREAM;

#define TEST 2200
#define T 93
#define NU 13
#define NX 36
#define NY 10

std::string dataset = "ARAB";