/* cf-test
purpose = "Atomic signed arithmetic wraps at the representable limit and bitwise operations return the old value."
clauses = ["atomics.types.int"]
mode = "run"
result = 42
*/
#include <atomic>
#include <climits>
int main() {
    std::atomic<int> a{INT_MAX};
    if (a.fetch_add(1) != INT_MAX || a.load() != INT_MIN) return 1;
    if (a.fetch_or(42) != INT_MIN) return 2;
    a.fetch_and(255);
    return a.load();
}
