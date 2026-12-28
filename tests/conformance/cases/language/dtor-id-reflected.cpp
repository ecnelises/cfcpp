/* cf-test
purpose = "A spliced type can be an argument of a destructor template-id."
clauses = ["expr.prim.id.dtor", "basic.splice", "temp.names"]
years = [26]
hosted = true
mode = "run"
result = 42
*/
#include <meta>
template<class T> struct A {
  ~A() {}
};
A<int> *get() noexcept;
static_assert(noexcept(get()->~A<[:^^int:]>()));
int main() { return 42; }
