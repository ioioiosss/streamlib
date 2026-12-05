#ifndef STREAMTOSINK_ASIO_RECEIVER_H
#define STREAMTOSINK_ASIO_RECEIVER_H

#include "base_receiver.h"

#include <asio.hpp>

namespace streamtosink {

class asio_receiver : public receiver_ifs {
public:
    asio_receiver(asio::io_context &io, ipv4_t mcast_addr, unsigned short mcast_port);

    void start(packet_callback_t) override;
    void stop() override;

private:
    // loop for receiving incoming packets
    void receiver_loop();

    // main socket 
    asio::ip::udp::socket socket_;

    // receiver state (is loop still working?)
    bool is_running_;

    // each time we receive new packet we call this cb
    packet_callback_t on_packet_;

    // the address from which we received the package
    asio::ip::udp::endpoint sender_addr_;

    // instead of allocating buffer for each new packet
    // we just reuse same buffer
    packet_buffer_t buffer_;
};

} // namespace streamtosink


#endif // STREAMTOSINK_ASIO_RECEIVER_H