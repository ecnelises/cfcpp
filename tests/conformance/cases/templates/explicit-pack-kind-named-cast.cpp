/* cf-test
purpose = "Retain the target of a static cast in a constant argument."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... U> int pick() { return 11; }
template<int... V> int pick() { return (V + ... + 0); }
int main() { return pick<static_cast<int>(42)>(); }
