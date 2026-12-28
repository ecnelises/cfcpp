/* cf-test
purpose = "A pointer type excludes a constant pack even when that candidate is declared first."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<int... V> int pick() { return 19; }
template<class... U> int pick() { return 42; }
int main() { return pick<int *>(); }
