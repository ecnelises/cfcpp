/* cf-test
purpose = "A named constant parameter does not start a parameter type."
clauses = ["dcl.ambig.res", "temp.param"]
mode = "run"
result = 42
*/
template<int N> constexpr int v(N);
int main() { return v<42>; }
