/* cf-test
purpose = "Class template-ids are types in an overloaded explicit argument list."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class X> struct Box {};
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
int main() { return pick<Box<short>, Box<int>>(); }
