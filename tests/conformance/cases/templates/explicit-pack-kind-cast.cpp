/* cf-test
purpose = "A functional cast remains a value even though its first token is a type."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<int... V> int pick() { return (V + ... + 0); }
template<class... U> int pick() { return 11; }
int main() { return pick<int(42)>(); }
