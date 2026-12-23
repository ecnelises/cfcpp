/* cf-test
purpose = "Order and compare erased and no-op handles consistently."
clauses = ["coroutine.handle.compare"]
mode = "run"
result = 42
hosted = true
*/
#include <coroutine>
struct P {};
int main() {
  std::coroutine_handle<> a;
  auto b = std::noop_coroutine();
  std::coroutine_handle<> c = b;
  if (!b || !c || a == c || b != c || !(a != b) || (c <=> c) != 0)
    return 1;
  return ((a < c) == (c > a)) && ((a < c) != (c < a)) ? 42 : 2;
}
