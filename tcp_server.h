#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <memory>
#include <vector>
#include <string>
#include <stdexcept>
#include <iostream>
#include "include/httplib.h"
#include "endpoints.h"

class TcpServer {
public:
    TcpServer(int port) : port_(port), is_running_(false) {
        std::cout << "[TcpServer] Created on port " << port_ << std::endl;
    }
    
    ~TcpServer() {
        stop();
        std::cout << "[TcpServer] Destroyed" << std::endl;
    }
    
    // Start server (blocking)
    bool start() {
        if (is_running_) {
            throw std::runtime_error("Server already running");
        }

        std::cout << "[TcpServer] Starting on 0.0.0.0:" << port_ << std::endl;
        printEndpoints();

        is_running_ = true;
        bool success = svr_.listen("0.0.0.0", port_);
        is_running_ = false;
        
        if (!success) {
            std::cerr << "[TcpServer] Failed to start server" << std::endl;
            printError();
            throw std::runtime_error("Failed to start server");
        }

        std::cout << "[TcpServer] Server stopped" << std::endl;
        return true;
    }
    
    // Stop server
    void stop() {
        if (is_running_ || svr_.is_running()) {
            std::cout << "[TcpServer] Stopping..." << std::endl;
            svr_.stop();
            is_running_ = false;
        }
    }
    
    bool isRunning() const {
        return is_running_;
    }
    
    // Get server instance for direct configuration
    httplib::Server& server() {
        return svr_;
    }
    
    // Register endpoint
    void registerEndPoint(std::unique_ptr<EndPoint> endpoint) {
        std::string path = endpoint->getPath();
        std::string method = endpoint->getMethod();
        
        std::cout << "[TcpServer] Registering: " << method << " " << path << std::endl;
        
        EndPoint* ep_ptr = endpoint.get();
        
        // Register with server
        if (method == "POST") {
            svr_.Post(path, [ep_ptr](const httplib::Request& req, httplib::Response& res) {
                ep_ptr->handle(req, res);
            });
        } else if (method == "GET") {
            svr_.Get(path, [ep_ptr](const httplib::Request& req, httplib::Response& res) {
                ep_ptr->handle(req, res);
            });
        }
        
        endpoints_.push_back(std::move(endpoint));
    }

private:
    int port_;
    bool is_running_;
    httplib::Server svr_;
    std::vector<std::unique_ptr<EndPoint>> endpoints_;
    
    void printEndpoints() const {
        std::cout << "[TcpServer] Registered endpoints:" << std::endl;
        for (const auto& ep : endpoints_) {
            std::cout << "  - " << ep->getMethod() << " " << ep->getPath() << std::endl;
        }
    }
    
    void printError() const {
        std::cerr << "[TcpServer] Error: Port " << port_ << " might be in use" << std::endl;
        std::cerr << "[TcpServer] Try: lsof -i :" << port_ << std::endl;
    }
};

#endif