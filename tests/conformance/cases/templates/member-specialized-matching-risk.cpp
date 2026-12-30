/* cf-test
purpose = "Accept matching explicit specifications with a potentially throwing member."
clauses = ["except.spec", "class.dtor"]
mode = "run"
result = 42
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
template<> B::~A() noexcept(false) { x = 42; }
int main() {
  {
    B b;
  }
  return x;
}
