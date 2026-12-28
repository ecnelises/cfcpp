/* cf-test
purpose = "Pass the type of an unevaluated expression to the type pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... U> int pick() { return 42; }
template<int... V> int pick() { return 19; }
int main() { return pick<decltype(42)>(); }
