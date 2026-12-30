/* cf-test
purpose = "Match explicit potentially throwing destructor specifications."
clauses = ["except.spec", "temp.expl.spec"]
mode = "run"
result = 42
*/
int x;
struct N {
  ~N() noexcept(false) {}
};
template<class T> struct A {
  ~A() noexcept(false) { x = 0; }
};
using B = A<int>;
template<> B::~A() noexcept(false) { x = 42; }
int main() {
  {
    B b;
  }
  return x;
}
