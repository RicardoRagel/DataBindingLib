#pragma once

#include "DB/Property.h"

#include <iostream>
#include <thread>
#include <chrono>
#include <string>

class Consumer {
public:
    Consumer(const std::string& name, DB::Int* itemsCounter) 
        : m_name(name)
        , m_itemsCounter(itemsCounter) 
    {
        
    }

    void run() 
    {
        if (!m_itemsCounter) {
            std::cout << "Consumer: Items counter is null, exiting ..." << std::endl;
            return;
        }
        
        while (true) 
        {
            if (m_itemsCounter->get() > 1)
                m_itemsCounter->set(m_itemsCounter->get() - 1);
            
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

private:
    std::string m_name;
    DB::Int* m_itemsCounter;
};
