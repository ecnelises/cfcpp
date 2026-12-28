/* cf-test
purpose = "Discard conflicting deductions from a value and an ordinary function argument."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<auto N> struct X {};
template<class T, T A> int run(T, X<A>) { return 40; }
int run(...) { return 2; }
int main() { return run(0, X<42>{}) + run(0, X<42u>{}); }
