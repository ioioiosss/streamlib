# Stream_To_Sink 

A library for filtering the incoming stream of Internet packets and redirecting them to a sink.


## Installation

### Prerequisites


- **C++20** compatible compiler (GCC 10+, Clang 10+)
- **CMake** 3.15 or higher

### Installing Dependencies

### Building from Source

### Build Options

## Quick Example

See main.cpp file

## Architecture

### Streamer class 

The most important class is the `streamer` class. It manages all sinks and redirects the packet stream to the sinks. (see `streamer.h` for class api)
All sinks are stored inside the streamer in a std::vector as shared_ptrs.

To create a new streamer, you can use the following code:

```cpp
  // create new streamer
  // with multicast address= 239.1.2.3 and
  // with multicast port= 31000
  streamtosink::streamer s{0xEF010203, 31000};
```

### Sinks
Sinks are used as the endpoint for what will happen to a packet. Currently, there is only one sink: the `callback_sink`, which is a subclass of the base sink class, `sinks_ifs`.
(see `base_sink.h` inside sinks foolder for sink api interface)


### File Organization

```
/streamtosink
├── include             
│   └── streamtosink        # Library source (headers)
│       ├── sinks               # All sinks live here
│       │   ├── base_sink.h         # Base sink class
│       │   └── callback_sink.h     # Callback sink
│       ├── streamer.h          # Base streamer class interface
│       └── packet.h            # Network packets utility
├── src                     # Library source (sources)
│   └── streamer.cpp            # Base streamer class implementation
├── main.cpp            # Example of usage
├── Readme.md           # Project overview
├── ...           
└── CMakeLists.txt      # Build configuration
```



