/* cf-test
purpose = "A fixed void argument also works through an identity alias."
clauses = ["temp.alias"]
mode = "run"
result = 42
*/
template<class T> using V = T;
template<class T> int f(V<void>) { return 42; }
int main() { return f<int>(); }
