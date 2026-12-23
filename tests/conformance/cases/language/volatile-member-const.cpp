/* cf-test
purpose = "Accept the volatile const order of cv-qualifiers"
clauses = ["class.mfct","dcl.type.cv","dcl.fct"]
mode = "run"
result = 42
*/
struct S {
  int x;
  int f() volatile const { return x; }
};
int main() {
  const volatile S s{42};
  return s.f();
}
