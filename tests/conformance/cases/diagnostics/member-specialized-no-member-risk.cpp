/* cf-test
purpose = "Compute an implicit non-throwing specification even if the primary allows exceptions."
clauses = ["except.spec", "temp.expl.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
int x;
struct N {
  ~N() noexcept(false) {}
};
template<class T> struct A {
  ~A() noexcept(false) { x = 0; }
};
using B = A<int>;
template<> B::~A() { x = 42; } // cf-fail
int main() {
  {
    B b;
  }
  return x;
}
