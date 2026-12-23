/* cf-test
purpose = "A local static instance uses the correct virtual table through destruction."
clauses = ["class.cdtor","class.dtor"]
mode = "run"
result = 42
*/
struct B {
  virtual ~B() {}
};
struct D : B {
  int n = 42;
};
const D &get() {
  static const D d;
  return d;
}
int main() { return get().n; }
