/* cf-test
purpose = "Reject indeterminate in the declaration prefix of a class template."
clauses = ["dcl.attr.indet", "temp.class"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
template<class T> [[indeterminate]] struct A {}; // cf-fail
int main() { return 42; }
