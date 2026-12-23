/* cf-test
purpose = "Prefer the less qualified volatile reference of two viable bindings"
clauses = ["class.mfct","dcl.type.cv","over.ics.rank"]
mode = "run"
result = 42
*/
struct S {
  int f() volatile { return 42; }
  int f() const volatile { return 0; }
};
int main() {
  S a;
  return a.f();
}
