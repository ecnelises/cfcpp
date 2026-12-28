/* cf-test
purpose = "A partial specialization must agree with the class-key of the primary template."
clauses = ["temp.class", "dcl.type.elab"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A;
template<class U> union A<U *> { U value; }; // cf-fail
