/* cf-test
purpose = "Require the definition used by a namespace-scope reference."
clauses = ["over.over", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> T f() { return 42; }
int (&r)() = f;
int main() { return r(); }
