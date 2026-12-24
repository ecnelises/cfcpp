/* cf-test
purpose = "An empty class has no participating value bits."
clauses = ["atomics.types.operations"]
mode = "run"
result = 42
*/
#include <atomic>
struct Empty {};
int main() {
  std::atomic<Empty> a;
  Empty expected;
  return a.compare_exchange_strong(expected, {}) ? 42 : 1;
}
