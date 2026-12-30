/* cf-test
purpose = "An attribute list cannot intervene between the closing parenthesis and the function parameter list."
clauses = ["dcl.ambig.res", "dcl.meaning"]
mode = "diagnose"
code = "E.decl.attribute"
*/
template<class T> int(f) [[maybe_unused]] (T a) { return a; } // cf-fail
int main() { return f(42); }
