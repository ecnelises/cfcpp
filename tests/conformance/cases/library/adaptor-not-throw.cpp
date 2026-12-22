/* cf-test
purpose = "An exception from the underlying predicate propagates out of the negator"
clauses = ["func.not.fn","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct F {
  bool operator()(int) { throw 42; }
};
int main() {
  auto f = std::not_fn(F{});
  static_assert(!noexcept(f(1)));
  try {
    f(1);
  } catch (int n) {
    return n;
  }
  return 1;
}
