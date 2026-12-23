/* cf-test
purpose = "Overload a const implicit object with a mutable lvalue object"
clauses = ["dcl.fct","basic.scope.scope","over.ics.rank"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int f() const { return 20; }
  int f(this S &) { return 22; }
};
int main() {
  S a;
  const S b{};
  return a.f() + b.f();
}
