#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <iostream>
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <string>

using namespace std;

// Structure for compression task
struct CompressionTask {
    string inputFile;
    string outputFile;
};

// Thread Pool Class
class ThreadPool {

private:

    // Work Queue
    queue<CompressionTask> tasks;

    // Worker Threads
    vector<thread> workers;

    // Mutex for synchronization
    mutex queueMutex;

    // Condition Variable
    condition_variable condition;

    // Shutdown Flag
    bool stopping;

    // Worker Function
    void workerFunction();

    // File Compression Function
    void compressFile(const string& input,
                      const string& output);

public:

    // Constructor
    ThreadPool(int numberOfThreads);

    // Add Task to Queue
    void enqueue(const string& input,
                 const string& output);

    // Shutdown Thread Pool
    void shutdown();

    // Destructor
    ~ThreadPool();

};

#endif