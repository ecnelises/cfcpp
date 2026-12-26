/* cf-test
purpose = "Check the declarator-id inside a function pointer parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T>
void apply(int (*T)(int)); // cf-fail
