/* cf-test
purpose = "Permit a custom deleter that needs no definition of the opaque resource."
clauses = ["unique.ptr.single.dtor", "temp.inst"]
mode = "run"
result = 42
*/
#include <memory>
int calls;
struct X;
struct Free {
  void operator()(X *) const { ++calls; }
};
struct B {
  virtual ~B() = default;
};
struct D : B {
  std::unique_ptr<X, Free> p;
};
int main() {
  int n;
  {
    D d;
    d.p.reset(reinterpret_cast<X *>(&n));
  }
  return calls + 41;
}
