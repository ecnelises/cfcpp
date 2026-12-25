/* cf-test
purpose = "The first declaration rule also applies to attributes following a function template name"
clauses = ["dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
template<class T> void f(T);
template<class T> void f [[noreturn]] (T) { throw 1; } // cf-fail
