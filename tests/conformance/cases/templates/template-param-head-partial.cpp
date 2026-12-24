/* cf-test
purpose = "Select a default supplied by the parameter of a partial specialization."
clauses = ["temp.arg.template", "temp.spec.partial"]
mode = "run"
result = 42
years = [26]
*/
template <class T> constexpr int n = sizeof(T);
template <template <class> auto> struct Box {};
template <class> struct X;
template <template <class = int> auto V> struct X<Box<V>> {
  static constexpr int k = V<>;
};
int main() { return X<Box<n>>::k + 38; }
