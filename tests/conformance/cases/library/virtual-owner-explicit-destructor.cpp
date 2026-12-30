/* cf-test
purpose = "Declare a separate destructor for a polymorphic owner of unique_ptr."
clauses = ["unique.ptr.single.dtor", "class.dtor"]
mode = "run"
result = 42
*/
#include <memory>
struct X;
struct B {
  virtual ~B();
  virtual void f();
};
struct D : B {
  std::unique_ptr<X> p;
  ~D();
};
int main() { return 42; }
