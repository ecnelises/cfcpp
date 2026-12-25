/* cf-test
purpose = "Do not accept partial specialization syntax for a function template"
clauses = ["temp.expl.spec", "temp.over.link"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> int f(T) { return 0; }
template<class U> int f<U*>(U*) { return 42; } // cf-fail
