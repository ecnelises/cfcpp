/* cf-test
purpose = "An abbreviated function parameter can supply the first argument of a binary concept"
clauses = ["dcl.spec.auto","dcl.fct"]
mode = "run"
result = 42
*/
#include <concepts>
int f(std::same_as<int> auto x) { return 42; }
int f(...) { return 0; }
int main() { return f(1) + f(2L); }
