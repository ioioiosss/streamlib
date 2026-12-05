#include "streamtosink/router.h"

using namespace streamtosink;

void router::add_sink(ipv4_t filter_ip, sink_ptr sink) {
  if (!sink) 
    return;

  sinks_.emplace_back( filter_ip, std::move(sink) );
}


void router::remove_sink(const sink_ptr& sink) {
  std::erase_if(sinks_, [&sink](const auto& entry) {
    return entry.second == sink;
  });
}

void router::on_packet(ipv4_t src_ip, const_packet_data_t data) const {
  for (const auto& [filter_ip, sink] : sinks_) {
    if (filter_ip == src_ip) {
      sink->on_packet(data);
    }
  }
}


std::size_t router::size() const {
  return sinks_.size();
}
