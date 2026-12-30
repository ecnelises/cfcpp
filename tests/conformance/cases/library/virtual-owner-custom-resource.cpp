/* cf-test
purpose = "Complete the element type before destruction with a custom template deleter."
clauses = ["unique.ptr.single.dtor", "temp.inst"]
mode = "run"
result = 42
*/
#include <memory>
struct X;
template<class T> struct Free {
  void operator()(T *p) const {
    static_assert(sizeof(T) > 0);
    delete p;
  }
};
struct B {
  virtual ~B() = default;
};
struct D : B {
  std::unique_ptr<X, Free<X>> p;
};
int n;
struct X {
  ~X() { n = 42; }
};
int main() {
  {
    D d;
    d.p.reset(new X);
  }
  return n;
}
