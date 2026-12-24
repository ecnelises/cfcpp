/* cf-test
purpose = "Do not implicitly move a member subobject."
clauses = ["expr.prim.id.unqual", "dcl.type.auto.deduct", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  int n;
};
decltype(auto) f(X i) { return (i.n); }
static_assert(std::is_same_v<decltype(f(X{})), int &>);
int main() { return 42; }
