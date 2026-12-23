/* cf-test
purpose = "Overload an implicit lvalue object with an explicit rvalue object"
clauses = ["dcl.fct","basic.scope.scope","over.ics.rank"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int f() & { return 20; }
  int f(this S &&s) { return 22; }
};
int main() {
  S a;
  return a.f() + S{}.f();
}
