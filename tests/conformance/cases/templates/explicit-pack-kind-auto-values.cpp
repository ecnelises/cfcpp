/* cf-test
purpose = "Deduce the types of two explicit constants after discarding the type pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<auto... A> int pick() { return (A + ... + 0); }
int main() { return pick<13, 29>(); }
