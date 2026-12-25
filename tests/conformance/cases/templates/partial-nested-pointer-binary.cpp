/* cf-test
purpose = "A nested function pack remains the same across two pointer parameters."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> int pick(T, T) { return 1; }
template<class R, class... A> int pick(R(*)(A...), R(*)(A...)) { return 42; }
int x(int a, long) { return a; }
int main() { return pick(x, x); }
