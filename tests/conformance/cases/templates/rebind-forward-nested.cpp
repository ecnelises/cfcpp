/* cf-test
purpose = "Materializing a pending function body creates a new demand on another forward declaration."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
template<class T> T add(T);
template<class T> T increment(T);
int use() { return add(40); }
template<class R> R add(R v) { return increment(increment(v)); }
template<class U> U increment(U v) { return v + 1; }
int main() { return use(); }
