/* cf-test
purpose = "An earlier address of a specialization demands its deferred definition."
clauses = ["temp.inst", "over.over"]
mode = "run"
result = 42
*/
template<class T> T get(T);
int (*p)(int) = &get;
template<class R> R get(R v) { return v + 2; }
int main() { return p(40); }
