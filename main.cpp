#include <iostream>
#include <csignal>
#include <atomic>
#include "tcp_server.h"
#include "endpoints.h"

// Global for signal handling
std::atomic<httplib::Server*> g_server{nullptr};

void signalHandler(int signal) {
    std::cout << "\n[Main] Signal " << signal << " received" << std::endl;
    if (g_server.load()) {
        std::cout << "[Main] Stopping server..." << std::endl;
        g_server.load()->stop();
    }
}

int main() {
    const int PORT = 8080;
    
    try {
        std::cout << "[Main] HTTP Server starting" << std::endl;
        
        TcpServer server(PORT);
        
        // Setup signal handler
        g_server.store(&server.server());
        std::signal(SIGINT, signalHandler);
        std::signal(SIGTERM, signalHandler);
        
        // Register endpoints
        server.registerEndPoint(std::make_unique<PhotosEndPoint>());
        server.registerEndPoint(std::make_unique<HealthEndPoint>());
        
        // Add root endpoint
        server.server().Get("/", [](const httplib::Request&, httplib::Response& res) {
            std::cout << "[Main] GET /" << std::endl;
            res.set_content("Server is running", "text/plain");
        });
        
        std::cout << "[Main] Starting server..." << std::endl;
        server.start();
        
    } catch (const std::exception& e) {
        std::cerr << "[Main] Error: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "[Main] Shutdown complete" << std::endl;
    return 0;
}