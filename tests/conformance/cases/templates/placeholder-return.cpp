/* cf-test
purpose = "Deduced returns must satisfy the type-constraint in their declaration"
clauses = ["dcl.spec.auto","dcl.type.auto.deduct"]
mode = "run"
result = 42
*/
#include <concepts>
std::integral auto f() { return 42; }
int main() { return f(); }
