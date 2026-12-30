/* cf-test
purpose = "Match explicit non-throwing destructor specifications."
clauses = ["except.spec", "temp.expl.spec"]
mode = "run"
result = 42
*/
int x;
struct N {
  ~N() noexcept(false) {}
};
template<class T> struct A {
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
