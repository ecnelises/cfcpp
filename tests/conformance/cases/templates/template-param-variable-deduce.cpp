/* cf-test
purpose = "Deduce a variable template from the type of a function argument."
clauses = ["temp.arg.template", "temp.deduct.type"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int val = 42;
template <template <class> auto> struct Box {};
template <template <class> auto V> int get(Box<V>) { return V<int>; }
int main() { return get(Box<val>{}); }
