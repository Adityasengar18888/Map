#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>
#include <ctime>
#include <vector>
#include <thread>
#include <chrono>

// Utility: Simple logger for program events

class Logger {
private:
    std::string logFile;
public:
    Logger(const std::string& filename) : logFile(filename) {}

    void log(const std::string& message) {
        std::ofstream file(logFile, std::ios::app);
        if (file.is_open()) {
            file << currentTime() << " : " << message << std::endl;
            file.close();
        }
    }

    std::string currentTime() {
        std::time_t now = std::time(nullptr);
        char buffer[80];
        std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
        return std::string(buffer);
    }
};


// Utility: SystemCommandBuilder - builds OS-specific commands

class SystemCommandBuilder {
public:
    static std::string buildOpenCommand(const std::string& filename) {
        std::string command;

        #ifdef _WIN32
            command = "start ";
        #elif __APPLE__
            command = "open ";
        #elif __linux__
            command = "xdg-open ";
        #else
            #error "Unsupported operating system"
        #endif

        command += filename;
        return command;
    }
};


// Utility: FileChecker - ensures file existence

class FileChecker {
public:
    static bool exists(const std::string& filename) {
        std::ifstream file(filename.c_str());
        return file.good();
    }
};


// Utility: ProgressBar - visual progress simulator

class ProgressBar {
private:
    int width;
public:
    ProgressBar(int w = 30) : width(w) {}

    void showProgress(const std::string& message) {
        std::cout << message << std::endl;
        for (int i = 0; i <= width; ++i) {
            std::cout << "\r[";
            for (int j = 0; j < width; ++j) {
                if (j < i) std::cout << "#";
                else std::cout << " ";
            }
            std::cout << "] " << i * 100 / width << "%";
            std::cout.flush();
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
        }
        std::cout << std::endl;
    }
};

// Core class: HtmlOpener - encapsulates the main logic

class HtmlOpener {
private:
    std::string filename;
    Logger logger;
    ProgressBar progress;

public:
    HtmlOpener(const std::string& fname, const std::string& logname)
        : filename(fname), logger(logname), progress(40) {}

    void run() {
        logHeader();

        std::cout << "Attempting to open '" << filename << "'..." << std::endl;
        logger.log("User requested to open file: " + filename);

        if (!FileChecker::exists(filename)) {
            handleMissingFile();
            return;
        }

        progress.showProgress("Preparing to open file...");

        std::string command = SystemCommandBuilder::buildOpenCommand(filename);
        logger.log("Executing command: " + command);

        int result = executeCommand(command);

        if (result == 0) {
            handleSuccess();
        } else {
            handleFailure();
        }

        logFooter();
    }

private:
    int executeCommand(const std::string& command) {
        return std::system(command.c_str());
    }

    void handleMissingFile() {
        std::cerr << "Error: The file '" << filename << "' was not found." << std::endl;
        logger.log("Error: File not found - " + filename);
    }

    void handleSuccess() {
        std::cout << "File opened successfully in your default browser!" << std::endl;
        logger.log("File opened successfully.");
    }

    void handleFailure() {
        std::cerr << "Error: Unable to execute command to open file." << std::endl;
        logger.log("Error: Command execution failed.");
    }

    void logHeader() {
        logger.log("================ Program Start ================");
    }

    void logFooter() {
        logger.log("================ Program End ==================");
    }
};

// =========================================================
// Extra utility: Displaying decorative text and tips
// =========================================================
namespace DisplayUtils {
    void showBanner() {
        std::cout << "===============================================" << std::endl;
        std::cout << "         Shortest Path Finder UTILITY v1.0         " << std::endl;
        std::cout << "===============================================" << std::endl;
    }

    void showTips() {
        std::cout << "\nTips:" << std::endl;
        std::cout << "1. Ensure 'index.html' exists in the same directory." << std::endl;
        std::cout << "2. You can rename the file, but update the code accordingly." << std::endl;
        std::cout << "3. Logs are saved to 'program.log'." << std::endl;
    }
}

//Configuration reader (simulated for verbosity)

class ConfigReader {
private:
    std::vector<std::string> lines;
public:
    ConfigReader() {}

    void simulateLoading() {
        std::cout << "\nLoading configuration..." << std::endl;
        for (int i = 0; i < 5; ++i) {
            std::cout << "Reading line " << i + 1 << " from config..." << std::endl;
            lines.push_back("Configuring line " + std::to_string(i + 1));
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void printLoaded() {
        std::cout << "\nLoaded Configuration Lines:" << std::endl;
        for (const auto& line : lines) {
            std::cout << " - " << line << std::endl;
        }
    }
};


// Main function

int main() {
    DisplayUtils::showBanner();

    ConfigReader config;
    config.simulateLoading();
    config.printLoaded();

    std::string filename = "index.html";
    std::string logfile = "program.log";

    HtmlOpener opener(filename, logfile);

    std::cout << "\nInitializing Road Routing ...\n" << std::endl;

    opener.run();

    DisplayUtils::showTips();

    std::cout << "\nProgram finished.\n";

    return 0;
}
