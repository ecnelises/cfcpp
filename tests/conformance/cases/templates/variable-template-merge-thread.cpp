/* cf-test
purpose = "Matching thread_local declarations refer to the intended per-thread object."
clauses = ["temp.inst", "dcl.stc"]
mode = "run"
result = 42
*/
template<class T> extern thread_local int v;
template<class T> thread_local int v = 42;
int main() { return v<int>; }
