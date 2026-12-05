#include "../include/thread_pool.h"
#include <zlib.h>
#include <fstream>
#include <array>
#include <stdexcept>

// Constructor
ThreadPool::ThreadPool(int numberOfThreads) {

    stopping = false;

    if (numberOfThreads <= 0) {
        throw invalid_argument("Number of threads must be greater than zero.");
    }

    cout << "Initializing Thread Pool..." << endl;

    for (int i = 0; i < numberOfThreads; i++) {

        workers.emplace_back(&ThreadPool::workerFunction, this);

    }

    cout << numberOfThreads << " Worker Threads Started." << endl;
}


// Add Task to Queue
void ThreadPool::enqueue(const string& input,
                         const string& output) {

    {
        lock_guard<mutex> lock(queueMutex);

        if (stopping) {
            throw runtime_error("Thread Pool is shutting down.");
        }

        CompressionTask task;

        task.inputFile = input;
        task.outputFile = output;

        tasks.push(task);
    }

    condition.notify_one();

    cout << "Task Added: " << input << endl;
}


// Worker Thread Function
void ThreadPool::workerFunction() {

    while (true) {

        CompressionTask task;

        {
            unique_lock<mutex> lock(queueMutex);

            condition.wait(lock, [this] {
                return stopping || !tasks.empty();
            });

            if (stopping && tasks.empty()) {
                return;
            }

            task = tasks.front();

            tasks.pop();
        }

        cout << "Compressing: " << task.inputFile << endl;

        compressFile(task.inputFile, task.outputFile);
    }
}


// File Compression Function
void ThreadPool::compressFile(const string& input,
                              const string& output) {

    ifstream inputFile(input, ios::binary);

    if (!inputFile.is_open()) {

        cerr << "Failed to open input file: "
             << input << endl;

        return;
    }

    gzFile outputFile = gzopen(output.c_str(), "wb");

    if (outputFile == nullptr) {

        cerr << "Failed to create output file: "
             << output << endl;

        return;
    }

    array<char, 8192> buffer;

    bool success = true;

    while (inputFile.read(buffer.data(), buffer.size())
           || inputFile.gcount() > 0) {

        int bytesRead = static_cast<int>(inputFile.gcount());

        int bytesWritten = gzwrite(
            outputFile,
            buffer.data(),
            bytesRead
        );

        if (bytesWritten != bytesRead) {

            success = false;

            cerr << "Compression write error: "
                 << output << endl;

            break;
        }
    }

    if (inputFile.bad()) {
        success = false;
    }

    int closeStatus = gzclose(outputFile);

    if (closeStatus != Z_OK) {
        success = false;
    }

    inputFile.close();

    if (success) {

        cout << "Compression Completed: "
             << output << endl;

    } else {

        cerr << "Compression Failed: "
             << input << endl;

    }
}


// Shutdown Thread Pool
void ThreadPool::shutdown() {

    {
        lock_guard<mutex> lock(queueMutex);

        if (stopping) {
            return;
        }

        stopping = true;
    }

    condition.notify_all();

    for (thread& worker : workers) {

        if (worker.joinable()) {
            worker.join();
        }
    }

    cout << "All Worker Threads Stopped." << endl;
}


// Destructor
ThreadPool::~ThreadPool() {

    shutdown();

}