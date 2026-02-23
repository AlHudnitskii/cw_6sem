#include "../include/backup.h"
#include <iostream>
#include <iomanip>
#include <sstream>

Logger::Logger(const std::string& log_path, bool v) 
    : verbose(v) {
    log_file.open(log_path, std::ios::out | std::ios::app);
    if (!log_file.is_open()) {
        std::cerr << "Warning: Could not open log file: " << log_path << std::endl;
    }
}

Logger::~Logger() {
    if (log_file.is_open()) {
        log_file.close();
    }
}

static std::string get_timestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

void Logger::info(const std::string& message) {
    std::lock_guard<std::mutex> lock(log_mutex);
    std::string log_msg = "[INFO] [" + get_timestamp() + "] " + message;
    
    if (verbose) {
        std::cout << log_msg << std::endl;
    }
    
    if (log_file.is_open()) {
        log_file << log_msg << std::endl;
    }
}

void Logger::error(const std::string& message) {
    std::lock_guard<std::mutex> lock(log_mutex);
    std::string log_msg = "[ERROR] [" + get_timestamp() + "] " + message;
    
    std::cerr << log_msg << std::endl;
    
    if (log_file.is_open()) {
        log_file << log_msg << std::endl;
    }
}

void Logger::warning(const std::string& message) {
    std::lock_guard<std::mutex> lock(log_mutex);
    std::string log_msg = "[WARNING] [" + get_timestamp() + "] " + message;
    
    if (verbose) {
        std::cout << log_msg << std::endl;
    }
    
    if (log_file.is_open()) {
        log_file << log_msg << std::endl;
    }
}

void BackupStats::print() const {
    std::cout << "\n========== Backup Statistics ==========\n";
    std::cout << "Files copied:        " << files_copied << "\n";
    std::cout << "Files skipped:       " << files_skipped << "\n";
    std::cout << "Files failed:        " << files_failed << "\n";
    std::cout << "Directories created: " << directories_created << "\n";
    
    double mb_copied = bytes_copied.load() / (1024.0 * 1024.0);
    std::cout << "Total data copied:   " << std::fixed << std::setprecision(2) 
              << mb_copied << " MB\n";
    std::cout << "=======================================\n";
}
