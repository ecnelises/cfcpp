/* cf-test
purpose = "Repeated variadic function pointers are more specific than repeated by-value parameters."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> int pick(T, T) { return 1; }
template<class R, class... A> int pick(R(*)(A...), R(*)(A...)) { return 42; }
int x(int a) { return a; }
int main() { return pick(x, x); }
