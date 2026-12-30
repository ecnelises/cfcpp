/* cf-test
purpose = "An initialized extern template cannot have a second definition."
clauses = ["basic.def.odr", "basic.def"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern int v = 42;
template<class U> int v = 2; // cf-fail
int main() { return v<int>; }
