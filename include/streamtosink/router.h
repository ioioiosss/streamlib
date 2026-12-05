#ifndef STREAMTOSINK_ROUTER_H
#define STREAMTOSINK_ROUTER_H

#include "sinks/base_sink.h"

namespace streamtosink {

// routes incoming packets to registered sinks based on source IPv4 address.
// note: pure in-memory routing component with no networking or threading dependencies.
class router {
public:
    router() = default;

    // register a (filter_ip, sink) route.
    // - one sink may be registered for multiple source IPs.
    // - multiple sinks may be registered for the same source IP.
    // - null sinks are ignored.
    void add_sink(ipv4_t filter_ip, sink_ptr sink);

    // remove all routes associated with the given sink.
    void remove_sink(const sink_ptr& sink);

    // dispatch a packet from src_ip to all matching sinks in registration order.
    // note: `data` is only guaranteed to be valid for the duration of this call.
    void on_packet(ipv4_t src_ip, const_packet_data_t data) const;

    // it useful for testing purpose to return the size of sinks array 
    std::size_t size() const;

private:
  std::vector<std::pair<ipv4_t, sink_ptr>> sinks_;
};


} // namespace streamtosink



#endif // STREAMTOSINK_ROUTER_H