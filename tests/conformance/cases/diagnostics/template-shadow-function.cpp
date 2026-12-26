/* cf-test
purpose = "A function template cannot bind the name of its template parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T>
void T(); // cf-fail
