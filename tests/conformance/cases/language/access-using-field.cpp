/* cf-test
purpose = "A public using-declaration introduces a protected base data member."
clauses = ["class.access.spec","namespace.udecl"]
mode = "run"
result = 42
*/
struct B {
protected:
  int n = 42;
};
struct D : B {
public:
  using B::n;
};
int main() {
  D d;
  return d.n;
}
