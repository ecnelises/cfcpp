/* cf-test
purpose = "A value-initialized first constant is retained before the next argument."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... U> int pick() { return 11; }
template<int... V> int pick() { return (V + ... + 0); }
int main() { return pick<int{}, 42>(); }
