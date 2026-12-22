/* cf-test
purpose = "An invented type parameter pack supplies the abbreviated function parameters"
clauses = ["dcl.spec.auto","dcl.fct","temp.constr.decl"]
mode = "run"
result = 42
*/
#include <concepts>
int sum(std::integral auto... xs) { return (xs + ... + 0); }
int main() { return sum(20, 22); }
