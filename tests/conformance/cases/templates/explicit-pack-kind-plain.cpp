/* cf-test
purpose = "Select the type overload when the competing pack expects constants."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... U> int pick() { return 42; }
template<int... V> int pick() { return 19; }
int main() { return pick<int>(); }
