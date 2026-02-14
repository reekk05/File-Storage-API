#pragma once
#include <vector>
#include <filesystem>
#include <fstream>
#include <optional>

namespace fs = std::filesystem;

class FileStorage {
    private:
    fs::path storage_path;

    public:
    FileStorage(const std::string& path) : storage_path(path){
        fs::create_directories(storage_path);
    }
    bool save_file(const std::string& filename, const std::string& content) {
        try{
            auto file_path= storage_path / filename;
            std::ofstream ofs(file_path, std::ios::binary);
            if (!ofs) return false;
            ofs.write(content.c_str(), content.size());
            return true;
        } catch(...){
            return false;
        }
    }
    
    std::optional<std::string> get_file(const std::string& filename) {
        try{
            auto file_path = storage_path / filename;
            if(!fs::exists(file_path)) return std::nullopt;

            std::ifstream ifs(file_path, std::ios::binary);
            if (!ifs) return std::nullopt;

            std::string content((std::istreambuf_iterator<char>(ifs)),
        std::istreambuf_iterator<char>());
        return content;
        } catch(...) {
            return std::nullopt;
        }
    }

    bool delete_file(const std::string& filename){
        try{
            auto file_path= storage_path / filename;
            return fs::remove(file_path);
        }catch(...){
            return false;
        }
    }

    std::vector<std::string> list_files(){
        std::vector<std::string> files;
        try{
            for (const auto& entry : fs::directory_iterator(storage_path)) {
                if (entry.is_regular_file())
                {
                    files.push_back(entry.path().filename().string());
                }
            }
        }catch(...) {}
        return files;
    }
};
