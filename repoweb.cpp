#include <filesystem>
#include <iostream>
#include <system_error>
#include <fstream>

namespace fs = std::filesystem;

int main() {
    fs::path p = "./.git";
    std::error_code ec;

    if (fs::exists(p, ec)) {
        std::cout << "Directory exists." << std::endl;
        if (fs::is_directory(p, ec)) {
            std::cout << "It is a directory." << std::endl;
            fs::path git_config_path = p / "config";
            if (fs::exists(git_config_path, ec)) {
                std::cout << "Git config file exists." << std::endl;
                std::ifstream file(git_config_path);
                if (file.is_open()) {
                    //std::cout << "Git config file content:" << std::endl;
                    std::string line;
                    while (std::getline(file, line)) {
                        //std::cout << line << std::endl;
                        size_t pos_url = line.find("url = ");
                        if (pos_url != std::string::npos) {
                            std::cout << "Found URL: " << line.substr(pos_url + 6) << std::endl;
                            // delete .git from the URL
                            size_t pos = line.find(".git");
                            /*if (pos != std::string::npos) {
                                line.erase(pos, 4);
                            }*/
                            std::cout << line.length() << std::endl;
                            std::cout << pos_url << std::endl;
                            std::cout << pos << std::endl;
                            std::string url = line.substr(pos_url + 6, line.length() - 6 - 4 - 1);
                            std::cout << "Extracted URL: " << url << std::endl;
                        }
                    }
                    file.close();
                } else {
                    std::cerr << "Failed to open Git config file." << std::endl;
                }
            } else {
                std::cout << "Git config file does not exist." << std::endl;
            }
        } else {
            std::cout << "It is not a directory." << std::endl;
        }
    } else {
        std::cout << "Directory does not exist." << std::endl;
    }

    if (ec) {
        std::cerr << "Error checking path: " << ec.message() << std::endl;
    }

    return 0;
}