/* cf-test
purpose = "Do not copy an explicit primary specification over the subobject-derived one."
clauses = ["except.spec", "temp.expl.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
int x;
struct N {
  ~N() noexcept(false) {}
};
template<class T> struct A {
  N n;
  ~A() noexcept { x = 0; }
};
using B = A<int>;
template<> B::~A() { x = 42; } // cf-fail
int main() {
  {
    B b;
  }
  return x;
}
