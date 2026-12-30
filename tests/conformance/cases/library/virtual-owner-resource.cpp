/* cf-test
purpose = "Construct a unique_ptr member in a separately defined constructor after defining its element."
clauses = ["unique.ptr.single.dtor", "unique.ptr.dltr.dflt", "class.base.init"]
mode = "run"
result = 42
*/
#include <memory>
struct X;
struct B {
  virtual ~B() = default;
};
struct D : B {
  std::unique_ptr<X> p;
  D();
};
struct X {
  int n = 42;
};
D::D() : p(new X) {}
int main() {
  D d;
  return d.p->n;
}
