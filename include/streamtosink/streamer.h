#ifndef STREAMTOSINK_STREAMER_H
#define STREAMTOSINK_STREAMER_H

#include <string>
#include <vector>
#include <utility>

#include "sinks/base_sink.h"

namespace streamtosink {


// streamer the main lib class 
// the class contain vector of sinks
class streamer {
public:
  // to create streamer we need multicast addresss and port

  // empty streamer without sinks
  streamer(ipv4_t mcast_addr, unsigned short mcast_port)
    : mcast_addr_(mcast_addr)
    , mcast_port_(mcast_port)
    , sinks_() {}


  // add new pair (ip, sink) to the sink list
  void add_sink(ipv4_t, sink_ptr);

  // remove sink from the sink list
  void remove_sink(sink_ptr);

  void on_packet(ipv4_t ip, const_packet_data_t data);

private:
  void connect_();

  ipv4_t mcast_addr_;
  unsigned short mcast_port_;
  std::vector<std::pair<ipv4_t, sink_ptr>> sinks_;
};



} // namespace streamtosink



#endif // !STREAMTOSINK_STREAMER_H