/* cf-test
purpose = "Keep the conditional operator in a non-type argument."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
int main() { return pick<true ? 42 : 1>(); }
