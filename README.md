# Shared Memory IPC using Qt

A high-performance inter-process communication (IPC) demonstration using Qt's `QSharedMemory` for sharing data between two separate processes.

## Overview

This project demonstrates how to use shared memory for communication between two processes:
- **Producer**: Creates a shared memory segment and writes data to it
- **Consumer**: Attaches to the existing shared memory segment and reads data from it

## Architecture

### Producer (`producer.cpp`)
- Creates a shared memory segment identified by key `"shared-memory"`
- Allocates 1024 bytes of shared memory
- Writes the message "Hello from app1!" to the shared memory
- Uses lock/unlock mechanisms to ensure thread-safe access
- Continues running in a Qt event loop

### Consumer (`consumer.cpp`)
- Attaches to the existing shared memory segment with key `"shared-memory"`
- Reads data from the shared memory
- Uses lock/unlock mechanisms to prevent race conditions
- Continues running in a Qt event loop

## Prerequisites

- **CMake**: Version 3.16 or higher
- **C++ Compiler**: Supporting C++20 standard
  - macOS: Clang (comes with Xcode Command Line Tools)
  - Linux: GCC 10+ or Clang 11+
  - Windows: MSVC 2019+ or MinGW-w64
- **Qt6 or Qt5**: Qt Core module installed
  - **macOS (Homebrew)**: 
    ```bash
    brew install qt@6
    # or for Qt5
    brew install qt@5
    ```
  - **Linux (Ubuntu/Debian)**:
    ```bash
    sudo apt update
    sudo apt install qt6-base-dev
    # or for Qt5
    sudo apt install qtbase5-dev
    ```
  - **Linux (Fedora/RHEL)**:
    ```bash
    sudo dnf install qt6-qtbase-devel
    # or for Qt5
    sudo dnf install qt5-qtbase-devel
    ```
  - **Windows**: Download from [Qt website](https://www.qt.io/download) or use package managers:
    ```powershell
    # Using Chocolatey
    choco install qt-sdk
    # Using vcpkg
    vcpkg install qt6:x64-windows
    ```

## Building the Project

### macOS / Linux

#### Step 1: Configure the Project

```bash
cd /path/to/shared_memory
cmake -B build -S .
```

To specify a custom Qt installation path:
```bash
cmake -B build -S . -DCMAKE_PREFIX_PATH=/path/to/qt
```

#### Step 2: Build

```bash
cmake --build build
```

For a specific build type:
```bash
# Debug build
cmake -B build -S . -DCMAKE_BUILD_TYPE=Debug
cmake --build build

# Release build (optimized)
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### Windows

#### Using Command Prompt / PowerShell

```cmd
cd C:\path\to\shared_memory
cmake -B build -S .
cmake --build build --config Release
```

#### Using Visual Studio

```cmd
cmake -B build -S . -G "Visual Studio 17 2022"
```
Then open `build/SharedMemory.sln` in Visual Studio.

#### Specifying Qt Path on Windows

```cmd
cmake -B build -S . -DCMAKE_PREFIX_PATH="C:\Qt\6.7.0\msvc2019_64"
```

### Advanced Build Options

```bash
# Build with verbose output
cmake --build build --verbose

# Build with parallel jobs (faster)
cmake --build build -j 8

# Install to system directories
cmake --build build --target install

# Clean build
cmake --build build --target clean
```

## Usage

### Running the Applications

#### macOS / Linux

1. **Start the Producer first** (in terminal 1):
   ```bash
   ./build/producer
   ```
   
   Expected output:
   ```
   APP1 Write Buffer:  "Hello from app1!"
   ```

2. **Start the Consumer** (in terminal 2):
   ```bash
   ./build/consumer
   ```
   
   Expected output:
   ```
   APP2 Read Buffer:  "Hello from app1!"
   ```

#### Windows (Command Prompt / PowerShell)

1. **Start the Producer first** (in terminal 1):
   ```cmd
   .\build\Release\producer.exe
   ```

2. **Start the Consumer** (in terminal 2):
   ```cmd
   .\build\Release\consumer.exe
   ```

#### Windows (from Visual Studio)

1. Right-click on `producer` project → Set as Startup Project → Press F5
2. Right-click on `consumer` project → Debug → Start New Instance

### Important Notes

- **Start the producer before the consumer** - The producer creates the shared memory segment, and the consumer attaches to it
- Both applications will continue running until manually terminated (Ctrl+C or Ctrl+Break on Windows)
- If you see "Failed to create shared memory segment" in producer, a previous instance may still exist. Restart your system or kill any lingering processes
- If you see "Failed to attach shared memory segment" in consumer, ensure the producer is running first

## Troubleshooting

### Qt Not Found

**Problem**: CMake cannot find Qt installation

**Solutions**:
- **macOS**: Ensure Qt is installed via Homebrew: `brew install qt@6`
- **Linux**: Install Qt dev packages: `sudo apt install qt6-base-dev`
- **Windows**: Specify Qt path explicitly:
  ```cmd
  cmake -B build -S . -DCMAKE_PREFIX_PATH="C:\Qt\6.7.0\msvc2019_64"
  ```
- **All Platforms**: Set environment variable:
  ```bash
  export CMAKE_PREFIX_PATH=/path/to/qt  # macOS/Linux
  set CMAKE_PREFIX_PATH=C:\Qt\6.7.0\msvc2019_64  # Windows
  ```

### C++20 Not Supported

**Problem**: Compiler doesn't support C++20

**Solutions**:
- Update your compiler:
  - **macOS**: `xcode-select --install`
  - **Linux**: Install newer GCC: `sudo apt install g++-10` or higher
  - **Windows**: Update Visual Studio to 2019 or later

### Shared Memory Already Exists

**Problem**: "Failed to create shared memory segment"

**Solutions**:
- Kill any running producer/consumer instances
- **Linux/macOS**: Remove shared memory manually:
  ```bash
  # List shared memory segments
  ipcs -m
  # Remove specific segment (replace SHMID with actual ID)
  ipcrm -m SHMID
  ```
- **Windows**: Restart the application or reboot

### Permission Denied (Linux)

**Problem**: Cannot create shared memory due to permissions

**Solutions**:
- Check shared memory limits:
  ```bash
  cat /proc/sys/kernel/shmmax
  cat /proc/sys/kernel/shmall
  ```
- Increase limits if needed (as root):
  ```bash
  sudo sysctl -w kernel.shmmax=268435456
  sudo sysctl -w kernel.shmall=268435456
  ```

### Build Fails on Windows

**Problem**: Build errors with MSVC

**Solutions**:
- Ensure you're using Developer Command Prompt for Visual Studio
- Or use CMake GUI to configure and generate the project
- Make sure Qt is built with the same compiler (MSVC vs MinGW)

## How It Works

### Shared Memory Mechanism

1. **Memory Creation**: Producer calls `QSharedMemory::create(1024)` to allocate a 1024-byte segment
2. **Memory Key**: Both processes use the same key `"shared-memory"` to identify the segment
3. **Locking**: Before accessing memory, processes call `lock()` to prevent race conditions
4. **Data Transfer**: 
   - Producer: Uses `memcpy()` to write data
   - Consumer: Reads data as a C-string
5. **Unlocking**: After access, processes call `unlock()` to allow others to access

### Thread Safety

The `lock()` and `unlock()` methods ensure mutual exclusion, preventing simultaneous access that could corrupt data or cause crashes.

## Current Limitations & Cons

### 1. **One-Way Communication Only**
- Current implementation only allows producer → consumer communication
- Consumer cannot send data back to producer

### 2. **Single Write/Read Operation**
- Data is written once at startup
- No mechanism for continuous data updates
- No notification system when data changes

### 3. **Fixed Memory Size**
- Hardcoded 1024-byte buffer
- Cannot dynamically adjust based on data size
- Wasted space for small messages, insufficient for large ones

### 4. **No Error Recovery**
- Applications exit immediately on failure
- No retry mechanism for attachment failures
- No cleanup of stale shared memory segments

### 5. **Platform Dependency**
- Relies on Qt framework (adds dependency overhead)
- Different behavior across operating systems
- May have permission issues on some systems

### 6. **Lack of Synchronization Protocol**
- Consumer must start after producer (timing dependency)
- No way to know if data is "fresh" or "stale"
- No acknowledgment mechanism

### 7. **Memory Leak Potential**
- If producer crashes, shared memory may persist
- No automatic cleanup on abnormal termination
- Requires manual cleanup or system restart

### 8. **Limited Scalability**
- Designed for two processes only
- Multiple consumers would require additional synchronization
- No support for message queuing

### 9. **Security Concerns**
- Shared memory key is hardcoded and predictable
- No authentication or encryption
- Any process knowing the key can access the data

### 10. **Event Loop Requirement**
- Both apps run `exec()` indefinitely
- Wastes resources after initial communication
- Not suitable for fire-and-forget scenarios

## Future Improvements

### Short-Term Enhancements

#### 1. **Bidirectional Communication**
```cpp
// Create two shared memory segments
QSharedMemory producerToConsumer("p2c");
QSharedMemory consumerToProducer("c2p");
```

#### 2. **Message Protocol**
Implement a structured message format:
```cpp
struct Message {
    uint32_t timestamp;
    uint32_t messageId;
    uint16_t dataLength;
    uint16_t checksum;
    char data[1000];
};
```

#### 3. **Signal-Based Notification**
Use Qt signals or POSIX semaphores to notify when new data is available:
```cpp
QSystemSemaphore semaphore("shared-memory-semaphore", 0);
// Producer signals after write
// Consumer waits on semaphore
```

#### 4. **Graceful Error Handling**
```cpp
if (!sharedMemory.create(1024)) {
    // Try to attach instead (maybe producer already running)
    if (!sharedMemory.attach()) {
        // Implement retry logic with backoff
    }
}
```

#### 5. **Automatic Cleanup**
```cpp
class SharedMemoryGuard {
    QSharedMemory& mem;
public:
    ~SharedMemoryGuard() { 
        mem.detach(); 
    }
};
```

### Medium-Term Enhancements

#### 6. **Ring Buffer Implementation**
- Support multiple messages without overwriting
- Implement producer-consumer queue pattern
- Add read/write pointers for circular buffer

#### 7. **Dynamic Memory Management**
```cpp
// Store metadata in first bytes
struct MemoryHeader {
    size_t totalSize;
    size_t usedSize;
    uint32_t version;
};
```

#### 8. **Multiple Consumer Support**
- Implement reference counting
- Add reader-writer locks
- Support broadcast/multicast patterns

#### 9. **Configuration System**
```cpp
// Load from config file
Config cfg("shared_memory.ini");
size_t memSize = cfg.get<size_t>("memory_size", 1024);
std::string key = cfg.get<std::string>("memory_key", "default");
```

#### 10. **Logging and Monitoring**
```cpp
// Add comprehensive logging
Logger::info("Shared memory created: {} bytes", size);
Logger::debug("Write operation: {} bytes", dataSize);

// Performance metrics
Metrics::record("write_latency_us", duration);
```

### Long-Term Enhancements

#### 11. **Lock-Free Data Structures**
Replace mutex-based locking with atomic operations for better performance:
```cpp
std::atomic<uint64_t> readIndex;
std::atomic<uint64_t> writeIndex;
// Implement lock-free ring buffer
```

#### 12. **Memory-Mapped File Backend**
```cpp
// Use memory-mapped files for persistence
boost::interprocess::managed_mapped_file segment(
    boost::interprocess::open_or_create,
    "shared_memory.dat",
    65536
);
```

#### 13. **Zero-Copy Serialization**
Integrate with libraries like FlatBuffers or Cap'n Proto for efficient serialization without copying.

#### 14. **Security Layer**
```cpp
// Add encryption
AES256 cipher(key);
std::vector<uint8_t> encrypted = cipher.encrypt(data);

// Add authentication
HMAC hmac(secret);
std::string signature = hmac.sign(data);
```

#### 15. **Cross-Platform Abstraction**
Create abstraction layer to support:
- POSIX shared memory (`shm_open`, `mmap`)
- Windows shared memory (`CreateFileMapping`)
- Boost.Interprocess for unified interface

#### 16. **Advanced Synchronization**
```cpp
// Implement read-write lock with priority
class RWLock {
    std::atomic<int> readers{0};
    std::atomic<bool> writer{false};
    // Priority queue for fairness
};
```

#### 17. **Schema Evolution**
Support versioning for backward compatibility:
```cpp
struct MessageV1 { /* fields */ };
struct MessageV2 : MessageV1 { /* new fields */ };

// Version negotiation on connection
```

#### 18. **Performance Optimization**
- Cache line alignment to prevent false sharing
- NUMA-aware memory allocation
- Huge pages support for reduced TLB misses

#### 19. **Distributed Support**
Extend to support network-based shared memory:
- RDMA (Remote Direct Memory Access) integration
- Shared memory over distributed systems

#### 20. **Monitoring Dashboard**
Create real-time visualization:
- Memory usage graphs
- Message throughput metrics
- Latency histograms
- Connection status

## Best Practices

1. **Always start the producer before consumer**
2. **Implement proper error handling** in production code
3. **Use appropriate memory size** based on your data requirements
4. **Clean up shared memory** on application exit
5. **Consider using unique keys** to avoid conflicts
6. **Test thoroughly** on target platforms
7. **Monitor memory usage** to prevent leaks

## Performance Considerations

### Advantages
- **Very fast**: No kernel involvement for data transfer (after setup)
- **Low latency**: Direct memory access without copying
- **High bandwidth**: Limited only by memory speed
- **Efficient**: Minimal CPU overhead

### Benchmarks (Typical)
- Latency: 100-500 nanoseconds (vs. 1-10 microseconds for pipes/sockets)
- Throughput: Several GB/s (depends on memory bandwidth)
- Overhead: Nearly zero after initial setup

## Alternatives to Consider

Depending on your use case, you might consider:

1. **Pipes/FIFOs**: Simpler for one-way streaming data
2. **Unix Domain Sockets**: Better for request-response patterns
3. **Message Queues (POSIX/System V)**: Built-in queuing and priority
4. **Memory-Mapped Files**: When persistence is needed
5. **ZeroMQ/nanomsg**: High-level messaging patterns
6. **gRPC/Protocol Buffers**: For typed, versioned communication
7. **Apache Arrow**: For columnar data exchange

## Contributing

We welcome contributions from everyone! Here's how you can help:

### Ways to Contribute

1. **Report Bugs**: Open an issue describing the bug and how to reproduce it
2. **Suggest Enhancements**: Share your ideas for new features or improvements
3. **Submit Pull Requests**: Fork the repository and submit your changes
4. **Improve Documentation**: Help make the docs clearer and more comprehensive
5. **Write Tests**: Add unit tests and integration tests
6. **Share Use Cases**: Tell us how you're using this project

### Getting Started

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Make your changes
4. Commit your changes (`git commit -m 'Add some amazing feature'`)
5. Push to the branch (`git push origin feature/amazing-feature`)
6. Open a Pull Request

### Code Style

- Follow C++20 best practices
- Use meaningful variable and function names
- Add comments for complex logic
- Keep functions focused and small
- Ensure code compiles without warnings

### Pull Request Guidelines

- Describe what your PR does and why
- Link to any related issues
- Ensure your code builds successfully
- Test your changes thoroughly
- Update documentation if needed

## License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

### What This Means

✅ **You CAN:**
- Use this project commercially
- Modify the source code
- Distribute your modifications
- Use this privately
- Sublicense

✅ **You MUST:**
- Include the original license and copyright notice

✅ **You CANNOT:**
- Hold the authors liable for any damages

The MIT License is one of the most permissive open-source licenses, encouraging widespread use and contribution.

## References

- [Qt QSharedMemory Documentation](https://doc.qt.io/qt-6/qsharedmemory.html)
- [Inter-Process Communication (IPC) Techniques](https://www.tldp.org/LDP/tlk/ipc/ipc.html)
- [Boost.Interprocess Documentation](https://www.boost.org/doc/libs/1_84_0/doc/html/interprocess.html)

## Author

**Bishal Goon**  
Email: contact.bishalgoon@gmail.com

---

**Last Updated**: November 18, 2025

