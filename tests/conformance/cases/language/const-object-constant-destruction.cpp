/* cf-test
purpose = "A constexpr destructor can modify the state of its const object."
clauses = ["expr.const","class.dtor"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr ~X() { ++n; }
};
constexpr int f() {
  const X x{42};
  return x.n;
}
static_assert(f() == 42);
int main() { return f(); }
