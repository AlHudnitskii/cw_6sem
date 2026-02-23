#ifndef BACKUP_H
#define BACKUP_H

#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <vector>
#include <filesystem>
#include <chrono>
#include <fstream>
#include <set>
#include <thread>

namespace fs = std::filesystem;

struct CopyTask {
    fs::path source;
    fs::path destination;

    CopyTask(const fs::path& src, const fs::path& dst)
        : source(src), destination(dst) {}
};

struct BackupStats {
    std::atomic<size_t> files_copied{0};
    std::atomic<size_t> files_skipped{0};
    std::atomic<size_t> files_failed{0};
    std::atomic<size_t> bytes_copied{0};
    std::atomic<size_t> directories_created{0};

    void print() const;
};

class Logger {
private:
    std::mutex log_mutex;
    std::ofstream log_file;
    bool verbose;

public:
    Logger(const std::string& log_path, bool verbose = true);
    ~Logger();

    void info(const std::string& message);
    void error(const std::string& message);
    void warning(const std::string& message);
};

class TaskQueue {
private:
    std::queue<CopyTask> tasks;
    std::mutex queue_mutex;
    std::condition_variable cv;
    bool finished;

public:
    TaskQueue() : finished(false) {}

    void push(const CopyTask& task);
    bool pop(CopyTask& task);
    void mark_finished();
    bool is_finished();
};

class BackupUtility {
private:
    fs::path source_path;
    fs::path dest_path;
    size_t num_threads;
    bool overwrite_mode;
    bool incremental_mode;
    std::set<std::string> exclusions;

    TaskQueue task_queue;
    BackupStats stats;
    Logger logger;

    std::vector<std::thread> workers;

    bool should_copy_file(const fs::path& src, const fs::path& dst);
    void scan_directory(const fs::path& src, const fs::path& dst);
    void worker_thread();
    bool copy_file(const fs::path& src, const fs::path& dst);
    bool is_excluded(const fs::path& path);

public:
    BackupUtility(const fs::path& src, const fs::path& dst,
                  size_t threads, bool overwrite, bool incremental,
                  const std::set<std::string>& excl);

    ~BackupUtility();

    void run();

    const BackupStats& get_stats() const { return stats; }
};

#endif
