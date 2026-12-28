/* cf-test
purpose = "An empty shared base cannot use the whole enclosing array for its pointer arithmetic."
clauses = ["class.mi", "expr.add", "expr.const"]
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
  Tag *p = &values[0];
  return (p + 2) - p; // cf-fail
}
constexpr int bad = test();
int main() { return 0; }
