#include <streamtosink/streamer.h>

using namespace streamtosink;

void streamer::add_sink(ipv4_t filter_ip, sink_ptr sink) {
  sinks_.push_back( {filter_ip, sink} );
}


void streamer::remove_sink(sink_ptr sink) {
  for (std::size_t i = 0; i < sinks_.size(); ++i) {
    if (sinks_[i].second == sink) {
      sinks_.erase(sinks_.begin() + i);
    }
  }
}

void streamer::on_packet(ipv4_t ip, const_packet_data_t data) {
  for (const auto &[filter_ip, sink] : sinks_) {
    if (filter_ip == ip) {
      sink->on_packet(data);
    }
  }
}

#include <iostream>
// just an example 
void streamer::connect_() {
  std::cout << mcast_addr_ << mcast_port_;
}