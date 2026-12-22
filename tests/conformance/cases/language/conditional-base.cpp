/* cf-test
purpose = "An lvalue derived arm adjusts to a non-leading base and keeps identity"
clauses = ["expr.cond","dcl.init.ref"]
mode = "run"
result = 42
*/
struct First {
  int a;
};
struct Base {
  int b;
};
struct Derived : First, Base {};
constexpr int run(bool first) {
  Derived d{{1}, {2}};
  Base b{7};
  (first ? d : b).b += 3;
  return d.b * 7 + b.b;
}
static_assert(run(true) == 42 && run(false) == 24);
int main() { return run(true); }
