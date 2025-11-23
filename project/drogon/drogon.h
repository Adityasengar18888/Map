#pragma once

// --- Standard Library Includes ---
#include <functional>
#include <string>
#include <memory>

// --- Framework Includes ---
#include "HttpController.h"
#include "json/json.h"

// --- Macro Definitions for convenience ---
#define DROGON_VERSION "1.0.0-apk"
#define LOG_TRACE std::cout << "[TRACE] "
#define LOG_DEBUG std::cout << "[DEBUG] "
#define LOG_INFO  std::cout << "[INFO] "

namespace drogon {

    // Forward declarations
    class HttpRequest;
    class HttpResponse;
    using HttpRequestPtr = std::shared_ptr<HttpRequest>;
    using HttpResponsePtr = std::shared_ptr<HttpResponse>;

    // --- The Main Application Class (Singleton) ---
    class Application {
    public:
        // Get the singleton instance of the app
        static Application& app();

        // Run the application's main event loop
        void run();

        // Configuration methods
        Application& setLogLevel(const std::string& level);
        Application& addListener(const std::string& ip, uint16_t port);
        Application& loadConfigFile(const std::string& filePath);
        Application& setThreadNum(size_t threadNum);
        
        // Method to register a controller
        template<typename T>
        Application& registerController() {
            //implementation
            LOG_INFO << "Registered a new controller." << std::endl;
            return *this;
        }

    private:
        // Private constructor for singleton pattern
        Application();
        ~Application() = default;

        // Disable copying
        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;
    };

    // --- Global shortcut ---
    inline Application& app() {
        return Application::app();
    }

}