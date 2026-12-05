#ifndef STREAMTOSINK_BASE_RECEIVER_H
#define STREAMTOSINK_BASE_RECEIVER_H

#include "packet.h"

namespace streamtosink {


// base class for all receivers
class receiver_ifs {
public:
    virtual ~receiver_ifs() = default;

    // start the receiver loop and handle packet callback
    virtual void start(packet_callback_t) = 0;

    // stop the receiver loop
    virtual void stop()  = 0;
};

} // namespace streamtosink

#endif // !STREAMTOSINK_BASE_RECEIVER_H