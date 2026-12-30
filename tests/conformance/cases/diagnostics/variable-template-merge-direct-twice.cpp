/* cf-test
purpose = "Direct initialization makes an extern declaration a definition."
clauses = ["basic.def.odr", "basic.def"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern T v(1);
template<class U> U v = 42; // cf-fail
int main() { return 42; }
