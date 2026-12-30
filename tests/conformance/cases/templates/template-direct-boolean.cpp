/* cf-test
purpose = "A boolean literal is an initializer."
clauses = ["dcl.ambig.res", "lex.bool"]
mode = "run"
result = 42
*/
template<class T> constexpr bool flag(true);
int main() { return flag<int> ? 42 : 1; }
