/* cf-test
purpose = "Examine every explicit argument of the candidate including the second pointer."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<int... V> int pick() { return 19; }
template<class... U> int pick() { return 42; }
int main() { return pick<short, int *>(); }
