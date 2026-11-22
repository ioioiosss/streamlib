#ifndef STREAMTOSINK_PACKET_H
#define STREAMTOSINK_PACKET_H

#include <cstdint>
#include <cstddef>
#include <span>

namespace streamtosink {

using ipv4_t              = uint32_t;
using packet_data_t       = std::span<std::byte>;
using const_packet_data_t = std::span<const std::byte>;

} // namespace streamtosink


#endif // !STREAMTOSINK_PACKET_H