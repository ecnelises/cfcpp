/* cf-test
purpose = "A constrained template parameter pack checks each element with a conjunction"
clauses = ["dcl.spec.auto","temp.param","temp.constr.decl"]
mode = "run"
result = 42
*/
#include <concepts>
template <std::integral... T> int sum(T... xs) { return (xs + ... + 0); }
int main() { return sum(1, 2, 39); }
