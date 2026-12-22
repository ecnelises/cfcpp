/* cf-test
purpose = "A failed any_cast from the empty state can be caught as bad_cast"
clauses = ["any.bad.any.cast","any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a;
  try {
    std::any_cast<int>(a);
  } catch (const std::bad_cast &) {
    return 42;
  }
  return 1;
}
