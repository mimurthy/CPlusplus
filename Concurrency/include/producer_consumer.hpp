#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <iostream>
#include <chrono>

namespace concurrency {

// TODO: producer / consumer
//  - a thread-safe queue (std::queue + std::mutex + std::condition_variable)
//      push(item), pop() that waits when empty
//  - a way to say "no more items" (a closed flag + notify_all), so consumers can stop
//  - one or more producer threads that push items
//  - one or more consumer threads that pop and process items
//  - later: bounded queue (producers wait when full), std::jthread + stop_token

std::queue<int> q1;
std::mutex mtx;
std::condition_variable cv;
bool done = false;          // set by the producer when no more items will come (guarded by mtx)

void producer() {
    int i =0;
    while (i < 50) {            
        {        
            std::unique_lock<std::mutex> ul(mtx);        
            cv.wait(ul, [](){ return q1.size() < 10;});            
            q1.push(i++);                    
        }        
        cv.notify_one();                                       
    }
    {
        std::lock_guard<std::mutex> lg(mtx);
        done = true;            // change the state under the lock...
    }
    cv.notify_all();            // ...then wake every consumer so it can see it
    std::cout << "Producer exiting after creating " << i << " Jobs" << std::endl;
}

void consumer() {
    while(true) {        
        std::unique_lock<std::mutex> ul(mtx);
        cv.wait(ul, [](){ return !q1.empty() || done;});
        if (q1.empty())         // done and nothing left: stop
            break;
        auto val = q1.front();
        q1.pop();        
        ul.unlock();
        cv.notify_one();
        std::cout << val << " ";                
    }
    std::cout << "Consumer exiting..." << std::endl;
}

}  // namespace concurrency
