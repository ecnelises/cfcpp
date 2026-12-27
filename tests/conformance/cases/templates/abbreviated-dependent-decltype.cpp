/* cf-test
purpose = "A later parameter can use an earlier placeholder's member in a decltype operand."
clauses = ["dcl.fct", "dcl.spec.auto", "temp.deduct.call", "basic.scope.param"]
mode = "run"
result = 42
*/
int add(auto a, decltype(a.n) b) { return a.n + b; }
struct A { int n; };
int main() { return add(A{40}, 2); }
