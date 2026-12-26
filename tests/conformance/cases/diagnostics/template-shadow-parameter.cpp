/* cf-test
purpose = "A prototype parameter with a default argument still binds its name."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<int N>
void reset(int N = 0); // cf-fail
