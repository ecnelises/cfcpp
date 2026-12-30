/* cf-test
purpose = "A grouped variable name can precede a copy initializer."
clauses = ["dcl.ambig.res", "dcl.meaning"]
mode = "run"
result = 42
*/
template<class T> constexpr T(v) = T(42);
int main() { return v<int>; }
