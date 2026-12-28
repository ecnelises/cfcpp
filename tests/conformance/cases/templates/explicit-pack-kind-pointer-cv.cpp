/* cf-test
purpose = "Treat a pointer to a const pointer as a single explicit type."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... U> int pick() { return 42; }
template<int... V> int pick() { return 19; }
int main() { return pick<int *const *>(); }
