#include <streamtosink/streamer.h>

using namespace streamtosink;

void streamer::add_sink(sink_ptr sink) {
  sinks_.push_back(sink);
}


void streamer::remove_sink(sink_ptr sink) {
  for (std::size_t i = 0; i < sinks_.size(); ++i) {
    if (sinks_[i] == sink) {
      sinks_.erase(sinks_.begin() + i);
    }
  }
}

void streamer::on_packet(ipv4_t ip, const_packet_data_t data) {
  for (const auto &sink : sinks_) {
    if (sink->filter_ip() == ip) {
      sink->on_packet(data);
    }
  }
}

#include <iostream>
// just an example 
void streamer::connect_() {
  std::cout << mcast_addr_ << mcast_port_;
}