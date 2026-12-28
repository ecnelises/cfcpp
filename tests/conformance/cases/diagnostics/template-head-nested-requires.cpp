/* cf-test
purpose = "Preserve the enclosing depth of a parameter named by a nested requires-clause."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T, template<class U> requires (sizeof(T) > 1) class F> struct A;
template<class X, template<class Y> requires (sizeof(Y) > 1) class G> struct A {}; // cf-fail
