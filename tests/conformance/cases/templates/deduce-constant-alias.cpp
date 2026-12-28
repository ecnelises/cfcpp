/* cf-test
purpose = "Deduce the declared type of a constant parameter after expanding an identity alias."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<class T> using Id = T;
template<long> struct X {};
template<class T, Id<T> N> int run(X<N>) { return N; }
int run(...) { return 1; }
int main() { return run(X<42>{}); }
