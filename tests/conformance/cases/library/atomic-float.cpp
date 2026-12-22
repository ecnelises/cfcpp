/* cf-test
purpose = "Compare exchange uses the value representation and distinguishes the two IEEE zero signs."
clauses = ["atomics.types.float","atomics.types.operations"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
    std::atomic<double> a{-0.0};
    double expected = 0.0;
    if (a.compare_exchange_strong(expected, 9.0)) return 1;
    if (!a.compare_exchange_strong(expected, 20.5)) return 2;
    double old = a.fetch_add(0.5);
    return int(old + a.load() + 0.5);
}
