#include <iostream>
#include <vector>

#include "lambda_examples.hpp"

int main()
{
    using namespace lambdas;

    std::cout << "add(20, 30)           = " << add(20, 30) << '\n';
    std::cout << "sum_with_init         = " << sum_with_init({1, 2, 3, 4, 5}, 15) << '\n';

    std::cout << "sorted                = ";
    for (int n : sorted_ascending({3, 1, 4, 1, 5, 9}))
        std::cout << n << ' ';
    std::cout << '\n';

    std::cout << "perform_operation     = "
              << perform_operation([](int a, int b) { return a + b; }, 10, 30) << '\n';
    std::cout << "capture_by_value      = " << capture_by_value() << '\n';
    std::cout << "capture_by_reference  = " << capture_by_reference() << '\n';

    auto m = mutable_counter();
    std::cout << "mutable_counter       = " << m.first_call << ", " << m.second_call
              << " (original " << m.original << ")\n";

    std::cout << "init_capture_move     = " << init_capture_move(20) << '\n';
    std::cout << "generic adder         = " << make_generic_adder()(1, 2) << ", "
              << make_generic_adder()(1.5, 2.5) << '\n';
    std::cout << "make_multiplier(3)(7) = " << make_multiplier(3)(7) << '\n';
    std::cout << "run_on_thread(21)     = " << run_on_thread(21) << '\n';
}
