/* cf-test
purpose = "Preserve the kind of an expanded arithmetic expression."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
template<int... U> int pass() { return pick<(U + 1)...>(); }
int main() { return pass<12, 28>(); }
