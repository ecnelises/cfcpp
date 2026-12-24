/* cf-test
purpose = "Select erroneous bits without observing their numeric value."
clauses = ["basic.indet", "expr.const", "class.bit"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  unsigned char a : 2, b : 3;
};
constexpr int test() {
  S s;
  s.a = s.b;
  s.a = 2;
  return 40 + s.a;
}
static_assert(test() == 42);
int main() { return 42; }
