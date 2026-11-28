#ifndef STREAMTOSINK_SINKS_BASE_SINK_H
#define STREAMTOSINK_SINKS_BASE_SINK_H

#include <string>
#include <string_view>
#include <memory>

#include "../packet.h"

namespace streamtosink {
namespace sinks {

// base class for all dependent sink classes
class sink_ifs {
public:
  virtual ~sink_ifs() = default;

  // every time the sink detects a packet 
  // and it comes from the correct IP address, 
  // we call this method. 
  // subclasses must implement it.
  virtual void on_packet(const_packet_data_t) = 0;
}; 


} // namespace sinks

using sink_ptr = std::shared_ptr<sinks::sink_ifs>;

} // namespace streamtosink


#endif // !STREAMTOSINK_SINKS_BASE_SINK_H