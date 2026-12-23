/* cf-test
purpose = "Select each of the four cv-qualified member overloads"
clauses = ["class.mfct","dcl.type.cv","over.ics.rank"]
mode = "run"
result = 42
*/
struct S {
  int f() { return 10; }
  int f() const { return 11; }
  int f() volatile { return 12; }
  int f() const volatile { return 9; }
};
int main() {
  S a;
  const S b{};
  volatile S c{};
  const volatile S d{};
  return a.f() + b.f() + c.f() + d.f();
}
