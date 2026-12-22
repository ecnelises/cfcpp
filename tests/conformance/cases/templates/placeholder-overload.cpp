/* cf-test
purpose = "The more constrained abbreviated overload wins after introducing parameters"
clauses = ["dcl.spec.auto","temp.constr.order"]
mode = "run"
result = 42
*/
#include <concepts>
int f(std::integral auto x) { return 7; }
int f(std::signed_integral auto x) { return 42; }
int main() { return f(2); }
