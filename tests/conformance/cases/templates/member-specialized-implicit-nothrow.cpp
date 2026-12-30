/* cf-test
purpose = "Keep the implicit non-throwing specification when no member can throw."
clauses = ["except.spec", "class.dtor"]
mode = "run"
result = 42
*/
int x;
struct N {
  ~N() noexcept(false) {}
};
template<class T> struct A {
  ~A() { x = 0; }
};
using B = A<int>;
template<> B::~A() { x = 42; }
int main() {
  {
    B b;
  }
  return x;
}
