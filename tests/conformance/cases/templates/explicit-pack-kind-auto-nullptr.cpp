/* cf-test
purpose = "Deduce the type of a null pointer constant in a placeholder value pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<auto... A> int pick() { return 41 + sizeof...(A); }
int main() { return pick<nullptr>(); }
