#include <filesystem>
#include <iostream>
#include <system_error>
#include <fstream>

namespace fs = std::filesystem;

fs::path git_path = "./.git";
fs::path git_config_path = git_path / "config";
std::error_code ec;

bool this_is_a_git_repo() {
    bool is_git_repo = false;
    if (fs::exists(git_path, ec)) {
        if (fs::is_directory(git_path, ec)) {
            if (fs::exists(git_config_path, ec)) {
                std::cout << ".git directory and config file are present. This is a git repository!" << std::endl;
                is_git_repo = true;
            } else {
                std::cout << "Git config file does not exist." << std::endl;
            }
        } else {
            std::cout << ".git in this folder is not a directory." << std::endl;
        }
    } else {
        std::cout << ".git-directory does not exist. This seems not to be a git repository!" << std::endl;
    }

    if (ec) {
        std::cerr << "Error checking path: " << ec.message() << std::endl;
    }

    return is_git_repo;
}

std::string extract_git_url_from_config() {
    std::string key_url = "url = ";
    size_t key_url_length = key_url.length();
    std::string git_suffix = ".git";
    size_t git_suffix_length = git_suffix.length();

    std::string url = "";

    std::ifstream file(git_config_path);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            size_t pos_url = line.find(key_url);
            if (pos_url != std::string::npos) {
                std::cout << "Found URL: " << line.substr(pos_url + key_url_length) << std::endl;
                
                size_t pos_git_suffix = line.find(git_suffix);
                if (pos_git_suffix != std::string::npos) {
                    url = line.substr(pos_url + key_url_length, line.length() - key_url_length - git_suffix_length - 1);
                    std::cout << "Extracted URL: " << url << std::endl;
                }
            }
        }
        file.close();
    } else {
        std::cerr << "Failed to open Git config file." << std::endl;
    }

    return url;
}

void open_git_repo_in_web() {
    
}

int main() {
    if (this_is_a_git_repo()) {
        std::string url = extract_git_url_from_config();
        std::cout << "URL: " << url << std::endl;
    }

    return 0;
}