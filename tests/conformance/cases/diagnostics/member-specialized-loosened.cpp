/* cf-test
purpose = "Reject an explicit throwing specification after an implicit non-throwing primary."
clauses = ["except.spec", "temp.expl.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
int x;
struct N {
  ~N() noexcept(false) {}
};
template<class T> struct A {
  ~A() { x = 0; }
};
using B = A<int>;
template<> B::~A() noexcept(false) { x = 42; } // cf-fail
int main() {
  {
    B b;
  }
  return x;
}
