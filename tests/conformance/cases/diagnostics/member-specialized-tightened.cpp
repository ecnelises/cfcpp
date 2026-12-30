/* cf-test
purpose = "Reject noexcept when the primary's implicit specification allows exceptions."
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
  ~A() { x = 0; }
};
using B = A<int>;
template<> B::~A() noexcept { x = 42; } // cf-fail
int main() {
  {
    B b;
  }
  return x;
}
