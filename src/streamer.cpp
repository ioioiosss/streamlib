#include <streamtosink/streamer.h>

using namespace streamtosink;

void streamer::add_sink(ipv4_t filter_ip, sink_ptr sink) {
  router_.add_sink(filter_ip, sink);
}


void streamer::remove_sink(sink_ptr sink) {
  router_.remove_sink(sink);
}

void streamer::on_packet(ipv4_t ip, const_packet_data_t data) {
  router_.on_packet(ip, data);
}
