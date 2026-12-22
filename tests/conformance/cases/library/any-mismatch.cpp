/* cf-test
purpose = "A failed value cast throws bad_any_cast with a diagnostic string"
clauses = ["any.bad.any.cast","any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = 1;
  try {
    std::any_cast<double>(a);
  } catch (const std::bad_any_cast &e) {
    return e.what() != nullptr ? 42 : 0;
  }
  return 0;
}
