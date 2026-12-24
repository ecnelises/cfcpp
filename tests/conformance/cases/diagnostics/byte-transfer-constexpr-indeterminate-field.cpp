/* cf-test
purpose = "Reject even a partial read of explicitly indeterminate storage."
clauses = ["basic.indet", "expr.const", "dcl.attr.indet", "class.bit"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
struct S {
  unsigned char a : 3;
};
constexpr int test() {
  [[indeterminate]] S s;
  auto a = s.a; // cf-fail
  a = 42;
  return a;
}
static_assert(test() == 42);
int main() { return 42; }
