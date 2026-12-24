/* cf-test
purpose = "An overloaded enum equality must not affect an atomic wait."
clauses = ["atomics.wait", "atomics.types.operations"]
mode = "run"
result = 42
*/
#include <atomic>
enum class Number { a, b };
bool operator==(Number, Number) { return true; }
int main() {
  std::atomic<Number> v(Number::a);
  v.wait(Number::b);
  return 42;
}
