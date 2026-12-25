/* cf-test
purpose = "Multi-element class template-ids remain more specific than a repeated type parameter."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class...> struct List {};
template<class T> int pick(T &, T &) { return 1; }
template<class... A> int pick(List<A...> &, List<A...> &) { return 42; }
int main() { List<int, double> x, y; return pick(x, y); }
