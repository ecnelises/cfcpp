/* cf-test
purpose = "Respect protected access in explicitly defaulted polymorphic transfers."
clauses = ["class.protected","class.copy.ctor","class.copy.assign"]
mode = "run"
result = 42
*/
struct A {
  int n = 42;
  virtual ~A() {}

protected:
  A() = default;
  A(const A &) = default;
  A &operator=(const A &) = default;
};
struct B : A {
  B() = default;
  B(const B &) = default;
  B &operator=(const B &) = default;
};
int main() {
  B b;
  B c = b;
  c = b;
  return c.n;
}
