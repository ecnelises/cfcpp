/* cf-test
purpose = "Dispatch a volatile-qualified override through a volatile base reference"
clauses = ["class.mfct","dcl.type.cv","class.virtual"]
mode = "run"
result = 42
*/
struct B {
  virtual int f() volatile { return 0; }
};
struct D : B {
  int f() volatile override { return 42; }
};
int main() {
  volatile D d;
  volatile B &b = d;
  return b.f();
}
