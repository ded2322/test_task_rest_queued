#ifndef REST_SENDER_H
#define REST_SENDER_H

#include <queue>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <atomic>
#include <vector>
#include <string>
#include <iostream>
#include "include/httplib.h"
#include "include/json.hpp"

using json = nlohmann::json;

struct Object {
    float x_c;
    float y_c;
    float width;
    float height;
    std::string label;
};

struct Message {
    double shot_lat;
    double shot_lon;
    std::vector<Object> objects;
};

struct QueueItem {
    Message message;
    std::vector<uint8_t> image_data;
};

class RestSender {
public:
    RestSender(const std::string& server_url, size_t max_queue_size) : server_url_(server_url)
        , max_queue_size_(max_queue_size), should_stop_(false)
        , sent_count_(0), dropped_count_(0) {
        
        worker_thread_ = std::thread(&RestSender::workerLoop, this);
    }
    
    ~RestSender() {
        should_stop_ = true;
        cv_.notify_one();
        
        if (worker_thread_.joinable()) {
            worker_thread_.join();
        }
    }
    
    void sendMessage(const Message& msg, const std::vector<uint8_t>& image) {
        std::lock_guard<std::mutex> lock(queue_mutex_);
        
        if (queue_.size() >= max_queue_size_) {
            queue_.pop();
            dropped_count_++;
        }
        
        QueueItem item;
        item.message = msg;
        item.image_data = image;
        
        queue_.push(item);
        sent_count_++;
        
        cv_.notify_one();
    }
    
    size_t getQueueSize() const {
        std::lock_guard<std::mutex> lock(queue_mutex_);
        return queue_.size();
    }
    
    size_t getSentCount() const {
        return sent_count_;
    }
    
    size_t getDroppedCount() const {
        return dropped_count_;
    }

private:
    std::string server_url_;
    size_t max_queue_size_;
    
    std::queue<QueueItem> queue_;
    mutable std::mutex queue_mutex_;
    std::condition_variable cv_;
    
    std::thread worker_thread_;
    std::atomic<bool> should_stop_;
    std::atomic<size_t> sent_count_;
    std::atomic<size_t> dropped_count_;
    
    void workerLoop() {
        while (!should_stop_) {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            
            cv_.wait(lock, [this] {
                return !queue_.empty() || should_stop_;
            });
            
            if (should_stop_ && queue_.empty()) {
                break;
            }
            
            if (!queue_.empty()) {
                QueueItem item = queue_.front();
                queue_.pop();
                lock.unlock();
                
                sendHttpRequest(item);
            }
        }
    }
    
    void sendHttpRequest(const QueueItem& item) {
        json j;
        j["shot_lat"] = item.message.shot_lat;
        j["shot_lon"] = item.message.shot_lon;
        j["objects"] = json::array();
        
        for (const auto& obj : item.message.objects) {
            json obj_json;
            obj_json["x_c"] = obj.x_c;
            obj_json["y_c"] = obj.y_c;
            obj_json["width"] = obj.width;
            obj_json["height"] = obj.height;
            obj_json["label"] = obj.label;
            j["objects"].push_back(obj_json);
        }
        
        std::string json_str = j.dump();
        std::string image_str(item.image_data.begin(), item.image_data.end());
        
        httplib::MultipartFormDataItems items = {
            {"payload_json", json_str, "", "application/json"},
            {"image", image_str, "image.jpg", "image/jpeg"}
        };
        
        httplib::Client cli(server_url_);
        auto res = cli.Post("/api/photos", items);
        
        if (res && res->status == 200) {
            std::cout << "[RestSender] Sent OK" << std::endl;
        } else {
            std::cout << "[RestSender] Send failed" << std::endl;
        }
    }
};

#endif