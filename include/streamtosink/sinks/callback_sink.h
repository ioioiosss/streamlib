#ifndef STREAMTOSINK_SINKS_CALLBACK_H
#define STREAMTOSINK_SINKS_CALLBACK_H

#include <functional>

#include "base_sink.h"

namespace streamtosink {

// custom packet callback
using packet_callback = std::function<void(const_packet_data_t data)>;

namespace sinks {


class callback_sink : public sink_ifs {
public:
  explicit callback_sink(ipv4_t filter_ip, const packet_callback &cb)
    : sink_ifs{filter_ip}
    , cb_{cb} {}

  void on_packet(const_packet_data_t data) override { cb_(data); };

private:
  packet_callback cb_;
};


} // namespace sinks
} // namespace streamtosink

#endif // !STREAMTOSINK_SINKS_CALLBACK_H