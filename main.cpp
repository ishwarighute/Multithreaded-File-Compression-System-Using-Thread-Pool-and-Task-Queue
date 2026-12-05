#include <iostream>
#include <string>
#include "include/thread_pool.h"

using namespace std;

int main() {

    cout << "======================================" << endl;
    cout << "   MULTITHREADED FILE COMPRESSION" << endl;
    cout << "======================================" << endl;

    int numberOfThreads;
    int numberOfFiles;

    cout << "\nEnter number of worker threads: ";
    cin >> numberOfThreads;

    if (numberOfThreads <= 0) {
        cout << "Invalid number of threads!" << endl;
        return 1;
    }

    try {

        ThreadPool pool(numberOfThreads);

        cout << "\nEnter number of files to compress: ";
        cin >> numberOfFiles;

        if (numberOfFiles <= 0) {
            cout << "Invalid number of files!" << endl;
            return 1;
        }

        cin.ignore();

        for (int i = 0; i < numberOfFiles; i++) {

            string inputFile;
            string outputFile;

            cout << "\nEnter input file path "
                 << i + 1 << ": ";

            getline(cin, inputFile);

            cout << "Enter output file name "
                 << i + 1 << ": ";

            getline(cin, outputFile);

            pool.enqueue(inputFile, outputFile);
        }

        cout << "\nAll compression tasks submitted!"
             << endl;

        cout << "\nWaiting for workers to finish..."
             << endl;

        pool.shutdown();

        cout << "\nAll compression tasks processed!"
             << endl;

    }
    catch (const exception& error) {

        cerr << "Error: " << error.what() << endl;

        return 1;
    }

    cout << "\nProgram finished successfully." << endl;

    return 0;
}