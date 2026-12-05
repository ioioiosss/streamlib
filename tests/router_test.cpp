#include <gtest/gtest.h>

#include <streamtosink/router.h>
#include <streamtosink/sinks/callback_sink.h>

#include <memory>

using namespace streamtosink;


TEST(RouterTest, BasicSinkAdding) {
    
    auto port = 12345;
    auto cb = [](const_packet_data_t data) {};
    
    // create router and add pair = (port, sink)
    // todo: it will be cool if we can just put lambda here without make_shared
    router r{};
    r.add_sink(port, std::make_shared<sinks::callback_sink>(cb));

    // now check we have at least one pair inside router
    EXPECT_EQ(r.size(), 1);
}