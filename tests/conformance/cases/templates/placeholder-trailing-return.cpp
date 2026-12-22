/* cf-test
purpose = "A trailing return type can use a constrained placeholder"
clauses = ["dcl.spec.auto","dcl.type.auto.deduct"]
mode = "run"
result = 42
*/
#include <concepts>
auto f() -> std::same_as<int> auto { return 42; }
int main() { return f(); }
