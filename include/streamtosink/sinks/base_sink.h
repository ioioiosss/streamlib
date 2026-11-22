#ifndef STREAMTOSINK_SINKS_BASE_SINK_H
#define STREAMTOSINK_SINKS_BASE_SINK_H

#include <string>
#include <string_view>
#include <memory>

#include "../packet.h"

namespace streamtosink {
namespace sinks {

// base class for all dependent sink classes
// requered filter ip for ctor
class sink_ifs {
public:

  // it confuses me that the base interface has a constructor 
  // and a filtering argument. 
  // maybe it would be better to have another base class to inherit from...
  explicit sink_ifs(ipv4_t filter_ip) 
    : ip_{filter_ip} {}

  virtual ~sink_ifs() = default;


  // it's more convenient to provide derived classes with 
  // clean access through this method 
  ipv4_t filter_ip() const noexcept { return ip_; }

  // every time the sink detects a packet 
  // and it comes from the correct IP address, 
  // we call this method. 
  // subclasses must implement it.
  virtual void on_packet(const_packet_data_t) = 0;

protected:
  ipv4_t ip_;
}; 


} // namespace sinks

using sink_ptr = std::shared_ptr<sinks::sink_ifs>;

} // namespace streamtosink


#endif // !STREAMTOSINK_SINKS_BASE_SINK_H