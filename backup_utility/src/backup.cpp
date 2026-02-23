#include "../include/backup.h"
#include <thread>
#include <algorithm>

BackupUtility::BackupUtility(const fs::path& src, const fs::path& dst,
                             size_t threads, bool overwrite, bool incremental,
                             const std::set<std::string>& excl)
    : source_path(src), dest_path(dst), num_threads(threads),
      overwrite_mode(overwrite), incremental_mode(incremental),
      exclusions(excl), logger("backup.log", true) {

    if (!fs::exists(source_path)) {
        throw std::runtime_error("Source path does not exist: " + source_path.string());
    }

    if (num_threads == 0) {
        num_threads = std::thread::hardware_concurrency();
        if (num_threads == 0) num_threads = 4;
    }

    logger.info("Backup utility initialized");
    logger.info("Source: " + source_path.string());
    logger.info("Destination: " + dest_path.string());
    logger.info("Threads: " + std::to_string(num_threads));
    logger.info("Overwrite mode: " + std::string(overwrite_mode ? "ON" : "OFF"));
    logger.info("Incremental mode: " + std::string(incremental_mode ? "ON" : "OFF"));
}

BackupUtility::~BackupUtility() {
    for (auto& worker : workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }
}

bool BackupUtility::is_excluded(const fs::path& path) {
    std::string filename = path.filename().string();
    return exclusions.find(filename) != exclusions.end();
}

bool BackupUtility::should_copy_file(const fs::path& src, const fs::path& dst) {
    if (!fs::exists(dst)) {
        return true;
    }

    if (overwrite_mode) {
        return true;
    }

    if (incremental_mode) {
        try {
            auto src_time = fs::last_write_time(src);
            auto dst_time = fs::last_write_time(dst);
            auto src_size = fs::file_size(src);
            auto dst_size = fs::file_size(dst);

            return (src_time > dst_time) || (src_size != dst_size);
        } catch (const fs::filesystem_error& e) {
            logger.warning("Error comparing files: " + std::string(e.what()));
            return true;
        }
    }

    return false;
}

void BackupUtility::scan_directory(const fs::path& src, const fs::path& dst) {
    try {
        if (!fs::exists(dst)) {
            fs::create_directories(dst);
            stats.directories_created++;
            logger.info("Created directory: " + dst.string());
        }

        for (const auto& entry : fs::directory_iterator(src)) {
            if (is_excluded(entry.path())) {
                logger.info("Excluded: " + entry.path().string());
                continue;
            }

            fs::path dest_path_item = dst / entry.path().filename();

            if (fs::is_directory(entry)) {
                scan_directory(entry.path(), dest_path_item);
            } else if (fs::is_regular_file(entry)) {
                task_queue.push(CopyTask(entry.path(), dest_path_item));
            }
        }
    } catch (const fs::filesystem_error& e) {
        logger.error("Error scanning directory " + src.string() + ": " + e.what());
    }
}

bool BackupUtility::copy_file(const fs::path& src, const fs::path& dst) {
    try {
        if (!should_copy_file(src, dst)) {
            stats.files_skipped++;
            logger.info("Skipped (unchanged): " + src.string());
            return true;
        }

        fs::path parent = dst.parent_path();
        if (!fs::exists(parent)) {
            fs::create_directories(parent);
        }

        fs::copy_file(src, dst, fs::copy_options::overwrite_existing);

        size_t file_size = fs::file_size(src);
        stats.bytes_copied += file_size;
        stats.files_copied++;

        logger.info("Copied: " + src.string() + " -> " + dst.string() +
                   " (" + std::to_string(file_size) + " bytes)");

        return true;
    } catch (const fs::filesystem_error& e) {
        stats.files_failed++;
        logger.error("Failed to copy " + src.string() + ": " + e.what());
        return false;
    }
}

void BackupUtility::worker_thread() {
    CopyTask task("", "");

    while (task_queue.pop(task)) {
        copy_file(task.source, task.destination);
    }
}

void BackupUtility::run() {
    auto start_time = std::chrono::high_resolution_clock::now();

    logger.info("Starting backup process...");

    for (size_t i = 0; i < num_threads; ++i) {
        workers.emplace_back(&BackupUtility::worker_thread, this);
        logger.info("Started worker thread " + std::to_string(i + 1));
    }

    logger.info("Scanning source directory...");
    scan_directory(source_path, dest_path);

    task_queue.mark_finished();
    logger.info("Directory scan completed. Waiting for workers to finish...");

    for (auto& worker : workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end_time - start_time);

    logger.info("Backup completed in " + std::to_string(duration.count()) + " ms");

    stats.print();
}
