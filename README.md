# Multithreaded File Compression System

## Project Description

The Multithreaded File Compression System is a C++ application that uses a Thread Pool to process multiple file compression tasks efficiently.

It uses worker threads, a task queue, mutexes, and condition variables to manage and execute compression jobs.

The ZLIB library is used to compress files.

## Technologies Used

- C++
- C++17
- Multithreading
- Thread Pool
- Mutex
- Condition Variable
- ZLIB Library
- CMake

## Features

1. Work Queue Management
2. Multiple Worker Threads
3. File Compression using ZLIB
4. Task Enqueue Function
5. Compression Status Reporting
6. Graceful Thread Shutdown

## Project Structure

```text
FileCompressionSystem/
│
├── include/
│   └── thread_pool.h
│
├── src/
│   └── thread_pool.cpp
│
├── main.cpp
├── CMakeLists.txt
└── README.md
```

## How It Works

1. The user enters the number of worker threads.
2. The user enters the number of files to compress.
3. Compression tasks are added to the work queue.
4. Worker threads retrieve tasks from the queue.
5. Files are compressed using ZLIB.
6. The program reports the compression status.
7. All worker threads are joined during shutdown.

## Compilation Requirements

- C++17 Compiler
- CMake
- ZLIB Development Library
- Thread Support

## Project Objective

To implement a reusable thread-pool library that processes a queue of file compression tasks using multiple worker threads.