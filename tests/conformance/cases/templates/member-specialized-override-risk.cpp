/* cf-test
purpose = "Honor matching written specifications even with a throwing subobject destructor."
clauses = ["except.spec", "temp.expl.spec"]
mode = "run"
result = 42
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
template<> B::~A() noexcept { x = 42; }
int main() {
  {
    B b;
  }
  return x;
}
