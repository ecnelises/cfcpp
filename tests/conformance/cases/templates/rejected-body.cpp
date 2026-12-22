/* cf-test
purpose = "An unselected function template does not instantiate its dependent body."
clauses = ["temp.inst","temp.over"]
mode = "run"
result = 0
*/
template<class T> int select(T t) { return t.member(); }
int select(int n) { return n; }
int main() { return select(42) == 42 ? 0 : 1; }
