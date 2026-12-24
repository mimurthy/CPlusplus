#include <iostream>
#include <thread>
#include <vector>
#include <numeric>
#include <algorithm>
#include <functional>
#include <memory>
#include <thread_overhead.hpp>
#include <producer_consumer.hpp>
#include <future>

using namespace std;

void performOperation(std::function<int(int,int)> funObj, int x, int y)
{
    cout << funObj(x, y) << endl;
}

void test_producer_consumer() { 
    
    cout << "--- Testing producer/consumer --------" << endl;

    std::thread t1(concurrency::producer);
    std::thread t2(concurrency::consumer);

    t1.join();
    t2.join();

    cout << "--- Testing producer/consumer Ends--------" << endl;
}


int main()
{
    std::thread t([] { std::cout << "Hello from thread\n"; });
    t.join();

    auto add = [](int x, int y){ return x + y;};
    cout << add(20,30) << endl;

    std::vector<int> numbers{1,2,3,4,5};
    auto sum = std::accumulate(begin(numbers), end(numbers),15, [](int total, int arg){ return total + arg;});
    cout << sum << endl;

    std::vector<int> nums{3,1,4,1,5,9};
    std::sort(nums.begin(), nums.end(), [](const int& a, const int& b){ return a < b; });
    for(const auto& x : nums)
        cout << x << " ";
    cout << endl;

    std::thread th([](){ cout << "Hello World from thread" << endl; });
    th.join();

    auto funObj = [](int x, int y){ return x + y;};
    performOperation(funObj, 10, 30);

    // capture by value

    auto up = make_unique<int>(20);

    // init capture
    auto upLamda = [up = std::move(up)](){ cout << *up << endl;};
    upLamda();
    
    test_producer_consumer();
    
    return 0;
}

