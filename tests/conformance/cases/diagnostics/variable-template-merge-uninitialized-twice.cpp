/* cf-test
purpose = "An object declaration without extern or an initializer is still a definition."
clauses = ["basic.def.odr", "basic.def"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> T v;
template<class U> U v; // cf-fail
int main() { return 42; }
