# RestSender

Non-blocking REST message sender with fixed-size queue.

## What is this

Implementation of RestSender class that:
- Sends HTTP POST requests with multipart/form-data (JSON + image)
- Non-blocking - `sendMessage()` returns immediately
- Uses fixed-size queue with worker thread
- Thread-safe operations
- Removes oldest messages when queue is full

## Technologies

- C++17
- cpp-httplib (HTTP client/server)
- nlohmann/json (JSON serialization)
- pthreads (multithreading)

## Files

- `rest_sender.h` - Main class (task implementation)
- `test_sender.cpp` - Test program
- `server` + helpers - HTTP server for testing

## Build

```bash
make
```

## Run

**Terminal 1:**
```bash
./server
```

**Terminal 2:**
```bash
./test_sender
```