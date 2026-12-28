/* cf-test
purpose = "Check additional type arguments after an ordinary type parameter."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class X, class... T> int pick(X) { return 40 + sizeof...(T); }
template<class X, int... N> int pick(X) { return (N + ... + 0); }
int main() { return pick<int, short, long>(0); }
