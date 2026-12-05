#include <streamtosink/asio_receiver.h>


using namespace streamtosink;

asio_receiver::asio_receiver(asio::io_context& io, ipv4_t mcast_addr, unsigned short mcast_port)
  : socket_(io)
  , is_running_(false)
{
  socket_.open(asio::ip::udp::v4());
  socket_.set_option(asio::ip::udp::socket::reuse_address(true));
  socket_.bind(asio::ip::udp::endpoint(asio::ip::udp::v4(), mcast_port));
  socket_.set_option(
    asio::ip::multicast::join_group(asio::ip::address_v4(mcast_addr))
  );
}



void asio_receiver::start(packet_callback_t cb) 
{
  // if we already running just return
  if (is_running_) 
    return;

  on_packet_ = std::move(cb);
  is_running_ = true;
  
  //  try to run receiver loop
  receiver_loop();
}


void asio_receiver::stop() 
{
  // set running flag to false and close the socket
  is_running_ = false;

  asio::error_code ec;
  if (socket_.is_open())
    socket_.close(ec); 
}


void asio_receiver::receiver_loop() 
{
  socket_.async_receive_from(
    asio::buffer(buffer_),
    sender_addr_,
    [this](const asio::error_code& ec, std::size_t bytes_received) {
      // At this point, I don't know what the best way to handle receiver errors. 
      if (ec == asio::error::operation_aborted) {
        // someone stop or close the socket
        is_running_ = false;
        return;
      } else if (ec) {
        // any other error need to be handle here
        is_running_ = false;
        return;
      }

      if (!is_running_)
        return;

      // convert from asio ip to our own ip type
      const ipv4_t src_ip = sender_addr_.address().to_v4().to_uint();
      // finally call the packet callback
      on_packet_(src_ip, const_packet_data_t{buffer_.data(), bytes_received});
      // and we continue to accept packages
      receiver_loop();

    } // lambda
  );
}
