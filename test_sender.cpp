#include <iostream>
#include <vector>
#include <random>
#include <thread>
#include <chrono>
#include "rest_sender.h"

std::vector<uint8_t> generateFakeImage(size_t size) {
    std::vector<uint8_t> data(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 255);
    
    for (size_t i = 0; i < size; i++) {
        data[i] = static_cast<uint8_t>(dis(gen));
    }
    
    return data;
}

Message createTestMessage() {
    Message msg;
    msg.shot_lat = 55.751244;
    msg.shot_lon = 37.618423;
    
    Object obj1;
    obj1.x_c = 0.5f;
    obj1.y_c = 0.4f;
    obj1.width = 0.05f;
    obj1.height = 0.1f;
    obj1.label = "person";
    
    Object obj2;
    obj2.x_c = 0.3f;
    obj2.y_c = 0.2f;
    obj2.width = 0.15f;
    obj2.height = 0.3f;
    obj2.label = "car";
    
    msg.objects.push_back(obj1);
    msg.objects.push_back(obj2);
    
    return msg;
}

int main() {
    std::cout << "RestSender Test Program" << std::endl;
    
    std::string server_url = "http://localhost:8080";
    size_t queue_size = 5;
    
    RestSender sender(server_url, queue_size);
    
    std::cout << "\nSending 10 messages..." << std::endl;
    
    for (int i = 0; i < 10; i++) {
        Message msg = createTestMessage();
        std::vector<uint8_t> image = generateFakeImage(1024);
        
        sender.sendMessage(msg, image);
        std::cout << "Message " << (i + 1) << " queued" << std::endl;
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    std::cout << "\nAll messages queued!" << std::endl;
    
    std::cout << "\nStatistics:" << std::endl;
    std::cout << "  Sent: " << sender.getSentCount() << std::endl;
    std::cout << "  Dropped: " << sender.getDroppedCount() << std::endl;
    std::cout << "  Queue: " << sender.getQueueSize() << std::endl;
    
    std::cout << "\nWaiting for queue to empty..." << std::endl;
    
    while (sender.getQueueSize() > 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << "Queue: " << sender.getQueueSize() << std::endl;
    }
    
    std::cout << "\nDone!" << std::endl;
    
    return 0;
}