/* cf-test
purpose = "Keep a default argument from a grouped declaration in the merged definition."
clauses = ["temp.fct", "dcl.fct.default"]
mode = "run"
result = 42
*/
template<class T> T((f))(T t = 42);
template<class T> T f(T x) { return x; }
int main() { return f<int>(); }
