/* cf-test
purpose = "Delete through the base and invoke the default deleter after defining its element type."
clauses = ["unique.ptr.single.dtor", "unique.ptr.dltr.dflt", "class.virtual"]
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
int n;
struct X {
  ~X() { n = 42; }
};
D::D() : p(new X) {}
int main() {
  B *b = new D;
  delete b;
  return n;
}
