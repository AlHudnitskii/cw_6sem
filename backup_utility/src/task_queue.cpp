#include "../include/backup.h"

void TaskQueue::push(const CopyTask& task) {
    std::lock_guard<std::mutex> lock(queue_mutex);
    tasks.push(task);
    cv.notify_one();
}

bool TaskQueue::pop(CopyTask& task) {
    std::unique_lock<std::mutex> lock(queue_mutex);

    cv.wait(lock, [this] {
        return !tasks.empty() || finished;
    });

    if (tasks.empty()) {
        return false;
    }

    task = tasks.front();
    tasks.pop();
    return true;
}

void TaskQueue::mark_finished() {
    std::lock_guard<std::mutex> lock(queue_mutex);
    finished = true;
    cv.notify_all();
}

bool TaskQueue::is_finished() {
    std::lock_guard<std::mutex> lock(queue_mutex);
    return finished && tasks.empty();
}
