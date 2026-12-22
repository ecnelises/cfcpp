/* cf-test
purpose = "A load in the same thread observes a preceding store on an atomic integer."
clauses = ["atomics.types.generic"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
int main() {
    std::atomic<int> v{1};
    v.store(42);
    return v.load();
}
