/* cf-test
purpose = "Match cv-qualifiers in either order at an out-of-class definition"
clauses = ["class.mfct","dcl.type.cv","dcl.fct"]
mode = "run"
result = 42
*/
struct S {
  int x;
  int f() const volatile;
};
int S::f() volatile const { return x; }
int main() {
  const volatile S s{42};
  return s.f();
}
