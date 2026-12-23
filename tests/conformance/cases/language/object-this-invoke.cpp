/* cf-test
purpose = "Invoke an explicit object function through its ordinary pointer"
clauses = ["dcl.fct","func.invoke"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <functional>
struct S {
  int x;
  int get(this const S &s, int y) { return s.x + y; }
};
int main() { return std::invoke(&S::get, S{2}, 40); }
