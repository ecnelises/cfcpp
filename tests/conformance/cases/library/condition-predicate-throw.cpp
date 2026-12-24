/* cf-test
purpose = "Propagate predicate exceptions under the caller lock."
clauses = ["thread.condition.condvarany", "thread.condvarany.wait"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
#include <type_traits>
struct Gate {
  bool locked = true;
  int n = 0;
  void lock() {
    locked = true;
    ++n;
  }
  void unlock() { locked = false; }
};
static_assert(!std::is_copy_constructible_v<std::condition_variable>);
static_assert(!std::is_move_constructible_v<std::condition_variable_any>);
static_assert(std::is_standard_layout_v<std::condition_variable>);
int main() {
  std::condition_variable_any cv;
  Gate g;
  try {
    cv.wait_for(g, std::chrono::seconds(1), []() -> bool { throw 42; });
  } catch (int n) {
    return g.locked && g.n == 0 ? n : 0;
  }
  return 1;
}
