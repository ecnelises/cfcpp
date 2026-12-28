/* cf-test
purpose = "An outer parameter and an inner parameter with the same index denote distinct types."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T, template<class U, T> class F> struct A;
template<class X, template<class Y, Y> class G> struct A {}; // cf-fail
