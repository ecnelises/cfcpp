/* cf-test
purpose = "Check matching function template declarations without instantiating the function"
clauses = ["dcl.attr.noreturn", "temp.over.link"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
template <class T> void f(T);
template <class U> [[noreturn]] void f(U u) { throw u; } // cf-fail
