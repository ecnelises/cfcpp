/* cf-test
purpose = "A final polymorphic object is thrown unchanged with no nested_exception base."
clauses = ["except.nested"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
struct Tag final {
  int n;
  explicit Tag(int x) : n(x) {}
  virtual ~Tag() = default;
};
int main() {
  try {
    try {
      throw 1;
    } catch (...) {
      std::throw_with_nested(Tag{42});
    }
  } catch (const Tag &t) {
    std::rethrow_if_nested(t);
    return t.n;
  }
  return 1;
}
