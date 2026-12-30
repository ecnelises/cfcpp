/* cf-test
purpose = "Reject a non-throwing specialization of a potentially throwing destructor."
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
  ~A() noexcept(false) { x = 0; }
};
using B = A<int>;
template<> B::~A() noexcept { x = 42; } // cf-fail
int main() {
  {
    B b;
  }
  return x;
}
