/* cf-test
purpose = "Group the same identifier twice in both declaration and definition."
clauses = ["temp.fct", "dcl.meaning"]
mode = "run"
result = 42
*/
template<class T> int((f))(T);
template<class T> int((f))(T x) { return x; }
int main() { return f(42); }
