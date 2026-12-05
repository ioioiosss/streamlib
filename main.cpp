#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "streamtosink/streamer.h"
#include "streamtosink/sinks/callback_sink.h"
#include "streamtosink/asio_receiver.h"
#include "streamtosink/packet.h"

#include <asio.hpp>

int main() {
  // ---------------------------------------------------------------------------
  // Streamer test
  // ---------------------------------------------------------------------------
  auto mcast_addr = asio::ip::make_address_v4("239.1.2.3").to_uint();;
  auto mcast_port = (unsigned short)12345;
  streamtosink::streamer s{mcast_addr, mcast_port};

  // create simple callback sink that print size of packet data 
  // with filter ip 31500
  auto filter_ip = 31500;
  auto cb = [](const streamtosink::const_packet_data_t data){
    std::cout << "data size: " << data.size() << "\n";
  };
  auto cb_sink = std::make_shared<streamtosink::sinks::callback_sink>(cb);
  
  // add sink to the streamer
  s.add_sink(filter_ip, cb_sink);

  // a new package arrived via the network
  std::vector<std::byte> packet1{std::byte{0x11}, std::byte{0x22}, std::byte{0x33}};
  s.on_packet(filter_ip, packet1);

  // and again
  // but with different ip now
  auto another_ip = 31501;
  std::vector<std::byte> packet2{std::byte{0x44}, std::byte{0x55}, std::byte{0x66}};
  s.on_packet(another_ip, packet2);

  
  // ---------------------------------------------------------------------------
  // Receiver test (note: run tests/mcast_sender.py before run main.cpp)
  // ---------------------------------------------------------------------------
  asio::io_context io;
  streamtosink::asio_receiver receiver{io, mcast_addr, mcast_port};
  receiver.start([](streamtosink::ipv4_t ip, streamtosink::const_packet_data_t data){
    std::cout << "new packet! size= " << data.size() << "bytes\n"; 
  });
  io.run();

  return 0;
}