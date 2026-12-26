/* cf-test
purpose = "A class template and its type parameter cannot bind the same name."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class Box> class Box; // cf-fail
