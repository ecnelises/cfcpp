/* cf-test
purpose = "Select the explicit specialization of a grouped function template-id."
clauses = ["temp.fct", "temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> T(f)(T v) { return v + 1; }
template<> int(f<int>)(int v) { return v + 2; }
int main() { return f(40); }
