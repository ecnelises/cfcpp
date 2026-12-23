/* cf-test
purpose = "A template redeclaration cannot drop the constexpr specifier."
clauses = ["temp.over.link","dcl.constexpr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template <class T> constexpr int f(T);
template <class U> int f(U y) { return y; } // cf-fail
