/* cf-test
purpose = "An alias cannot switch from a pointer to a reference on redeclaration"
clauses = ["temp.alias"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> using Ref = T*;
template<class U> using Ref = U&; // cf-fail
