/* cf-test
purpose = "Hash equal erased coroutine handles consistently."
clauses = ["coroutine.handle.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
#include <functional>
int main() {
  auto h = std::noop_coroutine();
  auto p = std::coroutine_handle<>::from_address(h.address());
  std::coroutine_handle<> e = h;
  return std::hash<std::coroutine_handle<>>{}(p) ==
                 std::hash<std::coroutine_handle<>>{}(e)
             ? 42
             : 1;
}
