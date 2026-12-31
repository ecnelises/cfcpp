/* cf-test
purpose = "Renaming both parameters of a primary with defaults does not specialize it."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class X, class Y = X> struct Choice {};
template<class T, class U> struct Choice<T, U> {}; // cf-fail
int main() { return 42; }
