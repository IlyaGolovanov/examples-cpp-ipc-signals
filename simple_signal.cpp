#include <iostream>
#include <signal.h>
#include <unistd.h>

// Simple flag to control program
bool keep_running = true;
bool crash_requested = false;
int crash_countdown = 0;

// Signal handler function
void signal_handler(int signal_number) {
    std::cout << "\nReceived signal: " << signal_number << std::endl;
    
    if (signal_number == SIGINT) {  // Ctrl+C
        std::cout << "Ctrl+C pressed! Exiting gracefully..." << std::endl;
        keep_running = false;
    }
    else if (signal_number == SIGUSR1) {  // Custom signal 1 - crash with delay
        std::cout << "Custom signal SIGUSR1 received!" << std::endl;
        std::cout << "*** CRASH MODE ACTIVATED! Program will crash in 5 seconds! ***" << std::endl;
        crash_requested = true;
        crash_countdown = 5;
    }
    else if (signal_number == SIGUSR2) {  // Custom signal 2 - immediate crash
        std::cout << "Custom signal SIGUSR2 received!" << std::endl;
        std::cout << "*** IMMEDIATE CRASH! ***" << std::endl;
        // Immediate segmentation fault
        int* null_ptr = nullptr;
        *null_ptr = 42;  // This will cause SIGSEGV immediately
    }
    else if (signal_number == SIGSEGV) {  // Segmentation fault
        std::cout << "SIGSEGV received! Segmentation fault detected!" << std::endl;
        std::cout << "This usually means a program bug. Exiting..." << std::endl;
        exit(1);
    }
}

int main() {
    std::cout << "Simple Signal Handler Demo" << std::endl;
    std::cout << "Process ID: " << getpid() << std::endl;
    std::cout << "Press Ctrl+C to exit gracefully" << std::endl;
    std::cout << "Or send SIGUSR1: kill -USR1 " << getpid() << " (crash with 5 second delay)" << std::endl;
    std::cout << "Or send SIGUSR2: kill -USR2 " << getpid() << " (immediate crash)" << std::endl;
    std::cout << "Program is running...\n" << std::endl;

    // Register signal handlers
    signal(SIGINT, signal_handler);   // Handle Ctrl+C
    signal(SIGUSR1, signal_handler);  // Handle custom signal 1
    signal(SIGUSR2, signal_handler);  // Handle custom signal 2
    signal(SIGSEGV, signal_handler);  // Handle segmentation fault

    // Main program loop
    int counter = 0;
    while (keep_running) {
        std::cout << "Working... " << ++counter;
        
        // Handle crash countdown
        if (crash_requested) {
            std::cout << " [CRASH IN " << crash_countdown << " SECONDS!]";
            crash_countdown--;
            
            if (crash_countdown <= 0) {
                std::cout << std::endl;
                std::cout << "*** TIME'S UP! CRASHING NOW! ***" << std::endl;
                // Trigger segmentation fault
                int* null_ptr = nullptr;
                *null_ptr = 42;  // This will cause SIGSEGV
            }
        }
        
        std::cout << std::endl;
        sleep(1);  // Wait 1 second (faster for countdown)
    }

    std::cout << "Program finished!" << std::endl;
    return 0;
}
