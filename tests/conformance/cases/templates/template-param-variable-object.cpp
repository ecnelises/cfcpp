/* cf-test
purpose = "Access a subobject of a specialized class variable."
clauses = ["temp.arg.template", "expr.ref"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int n;
};
template <class> constexpr X data{42};
template <template <class> auto V> int get() { return V<char>.n; }
int main() { return get<data>(); }
