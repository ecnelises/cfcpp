/* cf-test
purpose = "A lambda expression introduces a closure object template, not a function template."
clauses = ["dcl.ambig.res", "expr.prim.lambda"]
mode = "run"
result = 42
*/
template<class T> constexpr auto v([](T x) { return x; });
int main() { return v<int>(42); }
