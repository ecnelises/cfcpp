/* cf-test
purpose = "Redeclarations retain the type constraint of an invented parameter."
clauses = ["dcl.fct", "dcl.spec.auto", "temp.over.link", "temp.constr.decl"]
mode = "run"
result = 42
*/
#include <concepts>
int pick(std::integral auto x);
int pick(...) { return 2; }
int pick(std::integral auto y) { return y; }
int main() { return pick(40) + pick(1.0); }
