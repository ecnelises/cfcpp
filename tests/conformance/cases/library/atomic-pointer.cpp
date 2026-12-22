/* cf-test
purpose = "Pointer atomics scale a fetch-add by the element size and return the previous pointer."
clauses = ["atomics.types.pointer"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
    int data[3] = {1, 2, 42};
    std::atomic<int*> p(data);
    if (p.fetch_add(2) != data) return 3;
    return *p.load(std::memory_order_acquire);
}
