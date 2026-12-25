/* cf-test
purpose = "One pack shared between two template-ids is more specialized than two independent packs."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class... A> struct List{};
template<class... A> int f(List<A...>, List<A...>) { return 42; }
template<class... X, class... Y> int f(List<X...>, List<Y...>) { return 1; }
int main() { return f(List<int>{}, List<int>{}); }
