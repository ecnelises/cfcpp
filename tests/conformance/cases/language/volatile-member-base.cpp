/* cf-test
purpose = "Preserve volatile through adjustment to the second base"
clauses = ["class.mfct","dcl.type.cv","class.derived"]
mode = "run"
result = 42
*/
struct B {
  int x;
  int f() volatile { return x; }
};
struct A {
  int y;
};
struct D : A, B {};
int main() {
  volatile D d{{1}, {42}};
  return d.f();
}
