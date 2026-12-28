/* cf-test
purpose = "Bind a nonfinal explicit constant pack before deducing an ordinary parameter."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<int... N, class T> int pick(T) { return (N + ... + 0); }
template<class... U, class V> int pick(V) { return 12; }
int main() { return pick<17, 25>(0); }
