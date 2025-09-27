# 🍕 Multithreaded Pizzeria Simulator

An advanced C++ multithreaded pizzeria simulation system featuring socket-based inter-process communication, thread synchronization, and distributed kitchen management implementing producer-consumer patterns.

## ✨ Features

- **Multithreaded Architecture**: Concurrent kitchen operations with thread synchronization
- **Socket-Based IPC**: Inter-process communication between reception and kitchens
- **Producer-Consumer Pattern**: Efficient pizza production pipeline
- **Dynamic Kitchen Management**: Automatic kitchen scaling based on demand
- **Thread-Safe Operations**: Mutex and condition variable synchronization
- **Real-Time Simulation**: Live pizzeria operations with timing constraints

## 🚀 Quick Start

### Prerequisites
- C++ compiler with C++11 support
- Make build system
- Unix-like system (Linux/macOS)

### Installation
```bash
git clone <your-repo-url>
cd multithreaded-pizzeria-simulator
make
```

### Usage
```bash
# Run the pizzeria simulator
./plazza [cooking_time] [cooks_per_kitchen] [kitchen_refill_time]

# Example: 2s cooking, 2 cooks, 5s refill
./plazza 2 2 5
```

## 🏗️ Architecture

### Core Components
- **Reception**: Order management and kitchen coordination
- **Kitchens**: Pizza production with multiple cooks
- **IPC System**: Socket-based communication
- **Thread Management**: Synchronized concurrent operations

### Design Patterns
```cpp
class Kitchen {
    // Producer-Consumer pattern
    // Thread-safe pizza production
    // Dynamic resource management
};

class Reception {
    // Order distribution
    // Kitchen scaling
    // Load balancing
};
```

## 🧵 Threading Model

### Thread Synchronization
- **Mutex Locks**: Critical section protection
- **Condition Variables**: Thread coordination
- **Safe Queues**: Thread-safe data structures
- **Atomic Operations**: Lock-free operations where possible

### Kitchen Operations
- **Cooks**: Multiple threads per kitchen
- **Ingredient Management**: Shared resource handling
- **Order Processing**: Concurrent pizza production
- **Resource Refilling**: Periodic ingredient restocking

## 📡 Inter-Process Communication

### Socket Implementation
- **TCP Sockets**: Reliable communication
- **Non-blocking I/O**: Efficient resource usage
- **Message Protocol**: Structured data exchange
- **Error Handling**: Robust connection management

### Communication Flow
1. **Order Reception**: Client orders received
2. **Kitchen Assignment**: Load balancing algorithm
3. **Production Updates**: Real-time status reporting
4. **Completion Notification**: Order delivery confirmation

## 🎯 Performance Features

### Scalability
- **Dynamic Kitchen Creation**: On-demand resource allocation
- **Load Balancing**: Intelligent order distribution
- **Resource Optimization**: Efficient thread utilization
- **Memory Management**: Smart resource cleanup

### Optimization Techniques
- **Thread Pooling**: Reuse of worker threads
- **Lock-Free Queues**: High-performance data structures
- **Batch Processing**: Efficient order grouping
- **Caching**: Ingredient availability optimization

## 📊 System Requirements

### Performance Metrics
- **Throughput**: Orders per minute processing
- **Latency**: Average order completion time
- **Resource Usage**: Memory and CPU utilization
- **Scalability**: Performance under load

### Configuration Parameters
| Parameter | Description | Impact |
|-----------|-------------|--------|
| **Cooking Time** | Pizza preparation duration | Throughput |
| **Cooks per Kitchen** | Parallel processing capacity | Performance |
| **Refill Time** | Ingredient restocking interval | Availability |

## 🛠️ Build System

### Compilation
```bash
make          # Build the project
make clean    # Clean build artifacts
make re       # Clean and rebuild
```

### Build Configuration
- **C++ Standard**: C++11 or later
- **Threading**: POSIX threads (pthread)
- **Networking**: Berkeley sockets
- **Optimization**: -O2 for performance

## 🧪 Testing

### Test Scenarios
```bash
# Light load testing
./plazza 1 1 2

# Heavy load testing
./plazza 3 4 5

# Stress testing
./plazza 0.5 8 1
```

### Validation
- **Order Accuracy**: Correct pizza production
- **Thread Safety**: No race conditions
- **Resource Management**: Proper cleanup
- **Performance**: Throughput benchmarks

## 🔧 Technical Implementation

### Thread Safety
- **Critical Sections**: Mutex-protected operations
- **Deadlock Prevention**: Ordered lock acquisition
- **Memory Barriers**: Consistent data visibility
- **Exception Safety**: RAII resource management

### Error Handling
- **Socket Errors**: Connection failure recovery
- **Thread Errors**: Graceful thread termination
- **Resource Exhaustion**: Memory leak prevention
- **System Calls**: Error code propagation

## 📈 Use Cases

### Educational Applications
- **Multithreading**: Concurrent programming concepts
- **System Programming**: IPC and synchronization
- **Design Patterns**: Producer-consumer implementation
- **Performance**: Scalability and optimization

### Real-World Applications
- **Distributed Systems**: Microservice architecture
- **Load Balancing**: Request distribution algorithms
- **Resource Management**: Dynamic scaling systems
- **High-Performance Computing**: Parallel processing

## 🎮 Simulation Features

### Pizza Types
- **Margherita**: Classic tomato and mozzarella
- **Regina**: Tomato, mozzarella, ham, mushrooms
- **Americana**: Tomato, mozzarella, pepperoni
- **Fantasia**: Tomato, mozzarella, vegetables

### Kitchen Operations
- **Ingredient Preparation**: Chopping and preparation
- **Cooking Process**: Oven management and timing
- **Quality Control**: Pizza inspection and validation
- **Delivery**: Order completion and notification

---

**Built with ❤️ using C++ and advanced multithreading techniques**
