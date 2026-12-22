/* cf-test
purpose = "Failed replacement leaves the any without a value"
clauses = ["any.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
struct X {
  X() { throw 42; }
};
int main() {
  std::any a = 1;
  try {
    a.emplace<X>();
  } catch (int n) {
    return a.has_value() ? 0 : n;
  }
  return 2;
}
