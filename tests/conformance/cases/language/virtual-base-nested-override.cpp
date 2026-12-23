/* cf-test
purpose = "An overrider inside a shared branch adjusts to a different virtual subobject."
clauses = ["class.mi","class.virtual"]
mode = "run"
result = 42
*/
struct V {
  int n = 1;
  virtual int f() { return n; }
};
struct A : virtual V {
  int a = 42;
  int f() override { return a; }
};
struct B : virtual A {};
struct C : virtual A {};
struct D : B, C {};
int main() {
  D d;
  V &v = d;
  return v.f();
}
