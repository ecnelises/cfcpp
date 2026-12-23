/* cf-test
purpose = "Select the volatile overload from the member pointer target type"
clauses = ["class.mfct","dcl.type.cv","dcl.mptr","over.over"]
mode = "run"
result = 42
*/
struct S {
  int f() volatile { return 42; }
  int f() const { return 0; }
};
int main() {
  int (S::*p)() volatile = &S::f;
  S a;
  return (a.*p)();
}
