/* cf-test
purpose = "Retain object access on a base-qualified field."
clauses = ["class.access.base", "class.protected"]
mode = "run"
result = 42
*/
struct A {
protected:
  int n = 42;
};
struct B : A {
  friend struct F;
};
struct F {
  int f(B &b) { return b.A::n; }
};
int main() {
  B b;
  return F{}.f(b);
}
