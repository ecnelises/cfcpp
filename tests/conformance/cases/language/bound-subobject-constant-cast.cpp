/* cf-test
purpose = "Bind to the object denoted through a reference cast."
clauses = ["class.temporary", "expr.const"]
mode = "run"
result = 42
*/
struct A {
  int i;
};
constexpr const int &r = static_cast<const A &>(A{42}).i;
int main() { return r; }
