/* cf-test
purpose = "A derived allocation exception can be handled by its base in constant evaluation."
clauses = ["new.badlength","expr.const"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <new>
constexpr int f() {
  try {
    throw std::bad_array_new_length();
  } catch (const std::bad_alloc &a) {
    return a.what() != nullptr ? 42 : 0;
  }
}
static_assert(f() == 42);
int main() { return f(); }
