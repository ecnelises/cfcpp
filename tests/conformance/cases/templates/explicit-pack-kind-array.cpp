/* cf-test
purpose = "An array type excludes a constant pack without parsing its bound as a subscript expression."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<int... V> int pick() { return 19; }
template<class... U> int pick() { return 42; }
int main() { return pick<int[2]>(); }
