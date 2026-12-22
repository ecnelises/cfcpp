/* cf-test
purpose = "A clear flag is set atomically, tested and cleared again with release ordering."
clauses = ["atomics.flag","atomics.wait"]
mode = "run"
result = 42
*/
#include <atomic>
int main() {
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
    if (flag.test_and_set()) return 1;
    if (!std::atomic_flag_test_and_set(&flag)) return 2;
    flag.clear(std::memory_order_release);
    flag.notify_all();
    flag.wait(true, std::memory_order_acquire);
    return std::atomic_flag_test(&flag) ? 3 : 42;
}
