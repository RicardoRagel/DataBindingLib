#include "DB/Property.h"
#include "Producer.h"
#include "Consumer.h"

#include <vector>

int main() {
    DB::Int* itemsCounter = new DB::Int();
    itemsCounter->bind([](const int& value) { std::cout << "Total items: " << value << std::endl; });

    Producer producer1("Producer-1", itemsCounter);
    Producer producer2("Producer-2", itemsCounter);
    Consumer consumer1("Consumer-1", itemsCounter);
    Consumer consumer2("Consumer-2", itemsCounter);
    
    std::vector<std::thread> threads;
    
    threads.emplace_back(&Producer::run, &producer1);
    threads.emplace_back(&Producer::run, &producer2);
    threads.emplace_back(&Consumer::run, &consumer1);
    threads.emplace_back(&Consumer::run, &consumer2);
    
    for (auto& thread : threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    
    return 0;
}
