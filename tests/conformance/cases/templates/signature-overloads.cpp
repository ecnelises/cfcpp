/* cf-test
purpose = "Discard calls to deleted functions, ambiguous calls and calls without viable candidates."
clauses = ["temp.deduct", "over.match"]
mode = "run"
result = 42
*/
struct A {};
struct B {};
int probe(int) { return 12; }
void probe(A) = delete;
int probe(long) { return 1; }
template <class T> auto read(T x) -> decltype(probe(x)) { return probe(x); }
int read(...) { return 10; }
int main() { return read(A{}) + read(B{}) + read(3.0) + read(1); }
