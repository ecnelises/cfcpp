/* cf-test
purpose = "Allow the alignment assumption during constant evaluation."
clauses = ["ptr.align"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
constexpr int f() {
  int x = 42;
  return *std::assume_aligned<alignof(int)>(&x);
}
static_assert(f() == 42);
int main() { return f(); }
