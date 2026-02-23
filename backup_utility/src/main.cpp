#include "../include/backup.h"
#include <iostream>
#include <getopt.h>

void print_usage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [OPTIONS]\n\n";
    std::cout << "Multi-threaded backup utility\n\n";
    std::cout << "Required options:\n";
    std::cout << "  -s, --source PATH          Source directory path\n";
    std::cout << "  -d, --destination PATH     Destination directory path\n";
    std::cout << "\nOptional options:\n";
    std::cout << "  -t, --threads NUM          Number of worker threads (default: auto)\n";
    std::cout << "  -o, --overwrite            Overwrite existing files\n";
    std::cout << "  -i, --incremental          Incremental backup (skip unchanged files)\n";
    std::cout << "  -e, --exclude NAME         Exclude file/directory by name (can be used multiple times)\n";
    std::cout << "  -h, --help                 Show this help message\n";
    std::cout << "\nExamples:\n";
    std::cout << "  " << program_name << " -s /home/user/docs -d /backup/docs\n";
    std::cout << "  " << program_name << " -s /data -d /backup -t 8 -i\n";
    std::cout << "  " << program_name << " -s /src -d /dst -e temp -e cache\n";
}

int main(int argc, char* argv[]) {
    std::string source_path;
    std::string dest_path;
    size_t num_threads = 0;  // 0 = auto-detect
    bool overwrite_mode = false;
    bool incremental_mode = false;
    std::set<std::string> exclusions;
    
    // Опции командной строки
    static struct option long_options[] = {
        {"source",      required_argument, 0, 's'},
        {"destination", required_argument, 0, 'd'},
        {"threads",     required_argument, 0, 't'},
        {"overwrite",   no_argument,       0, 'o'},
        {"incremental", no_argument,       0, 'i'},
        {"exclude",     required_argument, 0, 'e'},
        {"help",        no_argument,       0, 'h'},
        {0, 0, 0, 0}
    };
    
    int opt;
    int option_index = 0;
    
    while ((opt = getopt_long(argc, argv, "s:d:t:oie:h", 
                              long_options, &option_index)) != -1) {
        switch (opt) {
            case 's':
                source_path = optarg;
                break;
            case 'd':
                dest_path = optarg;
                break;
            case 't':
                num_threads = std::stoul(optarg);
                break;
            case 'o':
                overwrite_mode = true;
                break;
            case 'i':
                incremental_mode = true;
                break;
            case 'e':
                exclusions.insert(optarg);
                break;
            case 'h':
                print_usage(argv[0]);
                return 0;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }
    
    // Проверка обязательных параметров
    if (source_path.empty() || dest_path.empty()) {
        std::cerr << "Error: Source and destination paths are required\n\n";
        print_usage(argv[0]);
        return 1;
    }
    
    try {
        // Создаём и запускаем утилиту резервного копирования
        BackupUtility backup(source_path, dest_path, num_threads,
                           overwrite_mode, incremental_mode, exclusions);
        backup.run();
        
        std::cout << "\nBackup completed successfully!\n";
        std::cout << "Log file: backup.log\n";
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
}
