/* cf-test
purpose = "Propagate the exception risk of a member destructor to the specialization."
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
