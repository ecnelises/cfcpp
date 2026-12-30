/* cf-test
purpose = "A grouped variable name can precede a braced initializer."
clauses = ["dcl.ambig.res", "dcl.init.list"]
mode = "run"
result = 42
*/
template<class T> constexpr T(v){42};
int main() { return v<int>; }
