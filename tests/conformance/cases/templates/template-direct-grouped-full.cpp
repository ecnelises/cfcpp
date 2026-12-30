/* cf-test
purpose = "Preserve the explicit arguments on a grouped variable template specialization."
clauses = ["dcl.ambig.res", "temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> constexpr T v = 0;
template<> constexpr int(v<int>) = 42;
int main() { return v<int>; }
