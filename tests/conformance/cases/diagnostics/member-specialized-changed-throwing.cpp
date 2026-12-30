/* cf-test
purpose = "Reject incompatible explicit specifications on a destructor specialization."
clauses = ["except.spec", "temp.expl.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
int x;
struct N {
  ~N() noexcept(false) {}
};
template<class T> struct A {
  ~A() noexcept { x = 0; }
};
using B = A<int>;
template<> B::~A() noexcept(false) { x = 42; } // cf-fail
int main() {
  {
    B b;
  }
  return x;
}
