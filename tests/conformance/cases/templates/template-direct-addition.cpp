/* cf-test
purpose = "Addition of two functional conversions excludes the declaration interpretation."
clauses = ["dcl.ambig.res", "expr.type.conv"]
mode = "run"
result = 42
*/
template<class T> constexpr T x(T(42) + T(0));
int main() { return x<int>; }
