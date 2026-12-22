/* cf-test
purpose = "An unrelated polymorphic base reaches the nested exception through a cross cast."
clauses = ["except.nested","expr.dynamic.cast"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
struct Tag {
  int n;
  explicit Tag(int x) : n(x) {}
  virtual ~Tag() = default;
};
int f() {
  try {
    throw 40;
  } catch (...) {
    std::throw_with_nested(Tag(2));
  }
  return 0;
}
int main() {
  try {
    f();
  } catch (const Tag &t) {
    try {
      std::rethrow_if_nested(t);
    } catch (int e) {
      return t.n + e;
    }
  }
  return 1;
}
