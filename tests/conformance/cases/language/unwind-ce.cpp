/* cf-test
purpose = "Constant evaluation can catch an exception thrown while exiting a scope in C++26."
clauses = ["except.ctor","expr.const"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
struct A {
  constexpr ~A() noexcept(false) { throw 42; }
};
constexpr int f() {
  try {
    A a;
  } catch (int value) {
    return value;
  }
  return 1;
}
static_assert(f() == 42);
int main() { return f(); }
