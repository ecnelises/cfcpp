/* cf-test
purpose = "Detect identity through an alias template."
clauses = ["temp.spec.partial.general", "temp.spec", "temp.alias"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec", "temp.alias"]
*/
template<class U> using Id = U;
template<class T> struct Choice {};
template<class T> struct Choice<Id<T>> {}; // cf-fail
int main() { return 42; }
