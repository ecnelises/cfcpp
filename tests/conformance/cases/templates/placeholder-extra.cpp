/* cf-test
purpose = "A constrained type parameter is inserted before explicit concept arguments"
clauses = ["dcl.spec.auto","temp.param"]
mode = "run"
result = 42
*/
#include <concepts>
template <std::same_as<int> T> int f(T x) { return 42; }
int f(...) { return 0; }
int main() { return f(1) + f(2L); }
