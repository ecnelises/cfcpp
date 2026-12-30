/* cf-test
purpose = "Inspect the layout of a final overriding class owning two forward-declared resources."
clauses = ["unique.ptr.single.dtor", "unique.ptr.single", "class.dtor"]
mode = "run"
result = 42
*/
#include <memory>
struct X;
struct B {
  virtual ~B();
  virtual void f();
};
struct D final : B {
  std::unique_ptr<X> p, q;
  D(int);
  void f() override;
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
