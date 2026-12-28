/* cf-test
purpose = "A reference to const is a type argument for an overloaded pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<int... V> int pick() { return 19; }
template<class... U> int pick() { return 42; }
int main() { return pick<const char &>(); }
