/* cf-test
purpose = "The declarator-id cannot redeclare the template parameter."
clauses = ["dcl.meaning", "temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> int(T)(int x) { return x; } // cf-fail
int main() {}
