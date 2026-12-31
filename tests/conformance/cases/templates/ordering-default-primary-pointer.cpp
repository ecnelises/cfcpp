/* cf-test
purpose = "Permit a class pointer pattern."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<class> struct Choice {};
template<class T> struct Choice<T *> {};
int main() { return 42; }
