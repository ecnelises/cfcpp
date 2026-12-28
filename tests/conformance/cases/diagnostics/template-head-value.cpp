/* cf-test
purpose = "A constant template parameter cannot change its type when defining a class template."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<int N> struct A;
template<long M> struct A {}; // cf-fail
