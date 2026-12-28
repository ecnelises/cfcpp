/* cf-test
purpose = "Do not remove qualification from a template argument nested in a dependent constant parameter type."
clauses = ["temp.over.link", "temp.param", "basic.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct Box { int n; };
template<class X, Box<const X> V> struct A;
template<class T, Box<T> V> struct A {}; // cf-fail
