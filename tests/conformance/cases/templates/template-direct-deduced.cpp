/* cf-test
purpose = "Deduce the variable type from a direct initializer."
clauses = ["dcl.ambig.res", "dcl.spec.auto"]
mode = "run"
result = 42
*/
template<class T> constexpr auto v(42);
int main() { return v<short>; }
