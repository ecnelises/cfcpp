/* cf-test
purpose = "Preserve the kind of an explicitly forwarded type pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
template<class... U> int pass() { return pick<U...>(); }
int main() { return pass<int, short>(); }
