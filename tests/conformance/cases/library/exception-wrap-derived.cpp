/* cf-test
purpose = "An existing nested_exception base is retained when a class lvalue is thrown."
clauses = ["except.nested"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
struct Tag : std::nested_exception {
  int n;
  explicit Tag(int val) : n(val) {}
};
int main() {
  try {
    try {
      throw 31;
    } catch (...) {
      Tag t(11);
      std::throw_with_nested(t);
    }
  } catch (const Tag &x) {
    try {
      std::rethrow_if_nested(x);
    } catch (int v) {
      return x.n + v;
    }
  }
  return 1;
}
