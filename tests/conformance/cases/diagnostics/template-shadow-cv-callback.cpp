/* cf-test
purpose = "A cv-qualified function pointer parameter cannot hide a type parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T>
void apply(int (*const T)(int)); // cf-fail
