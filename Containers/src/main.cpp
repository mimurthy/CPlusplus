#include <iostream>

#include "my_vector.hpp"
#include "my_string.hpp"

using namespace mine;
int main()
{
    // Write your vector and string checks here.
    std::cout << "Containers\n";

    vector<int> v1; // default constructor

    vector<int> v2(6); // parmeterise ctor

    vector<int> v3(6, 1); 
	
	/*vector<int> v2 = { 2,4,5,6 }; // ctor with initializer list	

	vector<int> v4 = v3; // copy ctor

	vector<int> v5 = {5,6,7}; 
	v5 = v4; // copy assignment operator

	vector<int> v6 = std::move(v3); // move copy ctor

	v6 = std::move(v5); // move assignment operator

	vector<int> v8(itr1, itr2); // 

	v8.push_back(10);
	int res = v8.pop_back();

	v8.emplace_back();

	v8.resize(20);

	// destructor

	v8.capacity();
	v8.size();

	v8[index] = 4;
	int res = v8[index];

	v8.erase();

	v8.insert();

	v8.clear();

	bool val = v8.empty();

	vector<int>::iterator it1 = v8.begin();
	vector<int>::iterator it2 = v8.begin();
	vector<int>::iterator it3 = v8.cbegin();
	vector<int>::iterator it4 = v8.cbegin();*/

    // Add support for swap
    return 0;
}
