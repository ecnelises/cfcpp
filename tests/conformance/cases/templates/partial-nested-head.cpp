/* cf-test
purpose = "One required class argument makes a template-id more specialized than an unrestricted pack."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class... A> struct List{};
template<class... A> int f(List<A...>) { return 1; }
template<class T, class... A> int f(List<T,A...>) { return 42; }
int main() { return f(List<int>{}); }
