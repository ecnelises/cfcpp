/* cf-test
purpose = "Reject allocations of abstract or void types during satisfaction."
clauses = ["expr.prim.req.simple", "expr.new", "class.abstract"]
mode = "run"
result = 42
hosted = true
*/
struct X {
  virtual void f() = 0;
};
template <class T>
concept Allocatable = requires { new T; };
static_assert(!Allocatable<X> && !Allocatable<void>);
int main() { return 42; }
