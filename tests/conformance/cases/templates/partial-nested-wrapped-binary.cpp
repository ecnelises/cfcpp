/* cf-test
purpose = "Two element types of one nested function pack may differ while both wrappers agree."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class> struct Function {};
template<class T> int pick(T &, T &) { return 1; }
template<class R, class... A>
int pick(Function<R(A...)> &, Function<R(A...)> &) { return 42; }
int main() { Function<int(int, long)> x, y; return pick(x, y); }
