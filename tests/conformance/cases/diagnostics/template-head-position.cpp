/* cf-test
purpose = "The type of a dependent constant parameter must refer to the same preceding parameter."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class A, class B, A V> struct Box;
template<class X, class Y, Y W> struct Box {}; // cf-fail
