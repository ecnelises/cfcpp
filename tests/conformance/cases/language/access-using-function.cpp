/* cf-test
purpose = "A public using-declaration introduces a protected member function."
clauses = ["class.access.spec","namespace.udecl"]
mode = "run"
result = 42
*/
struct B {
protected:
  int get() { return 42; }
};
struct D : B {
public:
  using B::get;
};
int main() {
  D d;
  return d.get();
}
