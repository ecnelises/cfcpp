/* cf-test
purpose = "A member function pointer parameter has a name inside its pointer declarator."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class Owner, int N>
void apply(int (Owner::*N)(int)); // cf-fail
