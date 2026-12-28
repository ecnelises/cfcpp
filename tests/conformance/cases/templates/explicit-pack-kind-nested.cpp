/* cf-test
purpose = "Match a class specialization containing another template-id."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class X> struct Box {};
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
int main() { return pick<Box<Box<short>>, Box<int>>(); }
