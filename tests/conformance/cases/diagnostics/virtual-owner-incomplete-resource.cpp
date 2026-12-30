/* cf-test
purpose = "Instantiate a custom deleter that requires a complete element at destruction."
clauses = ["unique.ptr.single.dtor", "temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
#include <memory>
struct X;
template<class T> struct Free {
  void operator()(T *p) const {
    static_assert(sizeof(T) > 0); // cf-fail
    delete p;
  }
};
struct B {
  virtual ~B() = default;
};
struct D : B {
  std::unique_ptr<X, Free<X>> p;
};
int main() {
  D d;
  return 42;
}
