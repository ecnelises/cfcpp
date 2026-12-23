/* cf-test
purpose = "Complete a specialization called by another instantiated template."
clauses = ["temp.over.link","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> T f(T);
template <class T> T g(T x) { return f(x); }
int main() { return g(42); }
template <class U> U f(U v) { return v; }
