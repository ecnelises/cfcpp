/* cf-test
purpose = "Classify both parenthesized and braced conversions before binding."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... U> int pick() { return 11; }
template<int... V> int pick() { return (V + ... + 0); }
int main() { return pick<int(12), int{30}>(); }
