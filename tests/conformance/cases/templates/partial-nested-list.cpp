/* cf-test
purpose = "An expansion inside a repeated class template-id is local to its argument list."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class...> struct List {};
template<class T> int pick(T &, T &) { return 1; }
template<class... A> int pick(List<A...> &, List<A...> &) { return 42; }
int main() { List<int> x, y; return pick(x, y); }
