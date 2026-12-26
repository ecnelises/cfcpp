/* cf-test
purpose = "A parameter of a qualified definition cannot bind its enclosing template parameter name."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> struct Box { void set(T); };
template<class U>
void Box<U>::set(U U) {} // cf-fail
