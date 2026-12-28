/* cf-test
purpose = "A redeclared class template must have an equivalent requires-clause."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> requires (sizeof(T) == 4) struct A;
template<class U> requires (sizeof(U) == 8) struct A {}; // cf-fail
