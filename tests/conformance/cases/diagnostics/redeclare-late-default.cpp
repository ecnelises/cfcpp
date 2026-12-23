/* cf-test
purpose = "A later declaration of a function template cannot add a default function argument."
clauses = ["temp.over.link","dcl.fct.default"]
mode = "diagnose"
code = "E.template.redecl"
*/
template <class T> int f(T x);
template <class U> int f(U y = 42) { return y; } // cf-fail
