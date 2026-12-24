/* cf-test
purpose = "Select a partial specialization with a variable template parameter."
clauses = ["temp.arg.template", "temp.spec.partial"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int val = 42;
template <template <class> auto> struct Box {};
template <class> struct Get;
template <template <class> auto V> struct Get<Box<V>> {
  static constexpr int value = V<char>;
};
int main() { return Get<Box<val>>::value; }
