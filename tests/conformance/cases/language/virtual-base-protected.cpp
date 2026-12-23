/* cf-test
purpose = "A protected virtual base remains accessible from derived member functions."
clauses = ["class.mi","class.access.base"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
class A : virtual protected V {
protected:
  V *ptr() { return this; }
};
struct D : A {
  int f() { return ptr()->n; }
};
int main() {
  D d;
  return d.f();
}
