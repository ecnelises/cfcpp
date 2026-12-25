/* cf-test
purpose = "A repeated wrapper pattern can match a function with no parameters."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class> struct Function {};
template<class T> int pick(T &, T &) { return 1; }
template<class R, class... A>
int pick(Function<R(A...)> &, Function<R(A...)> &) { return 42; }
int main() { Function<int()> x, y; return pick(x, y); }
