/* cf-test
purpose = "C++26 atomic minimum and maximum operations return the previous value."
clauses = ["atomics.types.int"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
int main() {
    std::atomic<int> a{50};
    if (a.fetch_min(4) != 50 || a.fetch_max(42) != 4) return 1;
    return a.load();
}
