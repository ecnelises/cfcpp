/* cf-test
purpose = "Pass a constant expression containing a type-id to a value pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<int... V> int pick() { return (V + ... + 0); }
template<class... U> int pick() { return 11; }
int main() { return pick<sizeof(int) + 38>(); }
