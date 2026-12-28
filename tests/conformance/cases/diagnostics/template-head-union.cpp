/* cf-test
purpose = "Reject a definition with a different kind of class-key."
clauses = ["basic.link", "temp.over.link", "temp.param", "dcl.type.elab"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> union A;
template<class U> struct A { U value; }; // cf-fail
