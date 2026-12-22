/* cf-test
purpose = "An exception pointer can be created, copied, released and rethrown in the same constant evaluation."
clauses = ["propagation","expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <exception>
constexpr int capture() {
  auto one = std::make_exception_ptr(42);
  auto two = one;
  one = nullptr;
  if (one || !two)
    return 1;
  try {
    std::rethrow_exception(two);
  } catch (int n) {
    return n;
  }
  return 2;
}
static_assert(capture() == 42);
int main() { return capture(); }
