/* cf-test
purpose = "A class partial specialization cannot introduce a default template argument."
clauses = ["temp.spec.partial.general", "temp.param"]
mode = "diagnose"
code = "E.template.parameter"
[cxx20]
clauses = ["temp.class.spec", "temp.param"]
*/
template<class T> struct X {};
template<class T = int> struct X<T *> {}; // cf-fail
int main() { return 42; }
