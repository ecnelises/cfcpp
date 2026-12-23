/* cf-test
purpose = "Store an explicit object function pointer in a polymorphic wrapper"
clauses = ["dcl.fct","func.wrap.func"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <functional>
struct S {
  int x;
  int get(this S s) { return s.x; }
};
int main() {
  auto f = std::function<int(S)>(&S::get);
  return f(S{42});
}
