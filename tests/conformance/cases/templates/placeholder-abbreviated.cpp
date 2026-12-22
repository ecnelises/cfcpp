/* cf-test
purpose = "A constrained abbreviated template discards a nonintegral candidate"
clauses = ["dcl.spec.auto","dcl.fct"]
mode = "run"
result = 42
*/
#include <concepts>
int f(std::integral auto x) { return x + 1; }
int f(...) { return 0; }
int main() { return f(41) + f(2.3); }
