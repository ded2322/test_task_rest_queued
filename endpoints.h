#ifndef ENDPOINTS_H
#define ENDPOINTS_H

#include <string>
#include <iostream>
#include "include/httplib.h"

// Base class for endpoints
class EndPoint {
public:
    virtual ~EndPoint() = default;
    virtual void handle(const httplib::Request& req, httplib::Response& res) = 0;
    virtual std::string getPath() const = 0;
    virtual std::string getMethod() const = 0;
};

// Photo upload endpoint
class PhotosEndPoint : public EndPoint {
public:
    std::string getPath() const override { 
        return "/api/photos"; 
    }
    
    std::string getMethod() const override { 
        return "POST"; 
    }
    
    void handle(const httplib::Request& req, httplib::Response& res) override {
        std::cout << "[PhotosEndPoint] POST /api/photos" << std::endl;
        
        // Check if multipart
        if (!req.is_multipart_form_data()) {
            std::cout << "[PhotosEndPoint] Error: not multipart/form-data" << std::endl;
            res.status = 400;
            res.set_content("{\"error\":\"Expected multipart/form-data\"}", "application/json");
            return;
        }
        
        std::cout << "[PhotosEndPoint] Received multipart data" << std::endl;
        
        // Process payload_json
        auto payload_it = req.files.find("payload_json");
        if (payload_it != req.files.end()) {
            std::cout << "[PhotosEndPoint] payload_json: " 
                      << payload_it->second.content.size() << " bytes" << std::endl;
        }
        
        // Process image
        auto image_it = req.files.find("image");
        if (image_it != req.files.end()) {
            std::cout << "[PhotosEndPoint] image: " 
                      << image_it->second.content.size() << " bytes" << std::endl;
            std::cout << "[PhotosEndPoint] filename: " 
                      << image_it->second.filename << std::endl;
        }
        
        // Success response
        res.set_content("{\"status\":\"success\"}", "application/json");
        std::cout << "[PhotosEndPoint] Request processed" << std::endl;
    }
};

// Health check endpoint
class HealthEndPoint : public EndPoint {
public:
    std::string getPath() const override { 
        return "/health"; 
    }
    
    std::string getMethod() const override { 
        return "GET"; 
    }
    
    void handle(const httplib::Request& req, httplib::Response& res) override {
        std::cout << "[HealthEndPoint] GET /health" << std::endl;
        res.set_content("{\"status\":\"healthy\"}", "application/json");
    }
};

#endif