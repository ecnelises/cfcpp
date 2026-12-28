/* cf-test
purpose = "Exclude a deduced constant pack for explicit type arguments."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<auto... A> int pick() { return (A + ... + 0); }
int main() { return pick<int, short>(); }
