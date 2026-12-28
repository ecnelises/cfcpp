/* cf-test
purpose = "A one-past pointer to an empty subobject cannot be downcast to the enclosing base class."
clauses = ["class.mi", "expr.add", "expr.const", "expr.static.cast"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
struct Empty {
  constexpr int answer() const { return 42; }
};
struct Tag : Empty {};
struct Box : virtual Tag {
  int value = 19;
};
constexpr int test() {
  Box values[3]{};
  Empty *p = &values[0];
  auto q = static_cast<Tag *>(p + 1); // cf-fail
  return q != nullptr;
}
constexpr int bad = test();
int main() { return 0; }
