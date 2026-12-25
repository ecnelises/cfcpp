/* cf-test
purpose = "After a default a primary class template requires another default or a pack."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template.parameter"
*/
template<class T = int, class U> struct X {}; // cf-fail
int main() { return 42; }
