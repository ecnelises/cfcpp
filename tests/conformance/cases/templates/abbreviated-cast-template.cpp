/* cf-test
purpose = "A placeholder expression in a template argument does not supply an extra template parameter."
clauses = ["dcl.fct", "dcl.spec.auto", "expr.type.conv"]
mode = "run"
result = 42
years = [23, 26]
*/
template<int> struct Value { int n; };
int add(Value<auto(5)> a, auto b) { return a.n + b; }
int main() { return add(Value<5>{40}, 2); }
