/* cf-test
purpose = "Infer the type of a constant parameter in a nested class template specialization."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<long N> struct Box {};
template<class> struct Select {
  static constexpr int value = 1;
};
template<class T, T V> struct Select<Box<V>> {
  static constexpr int value = V;
};
int main() { return Select<Box<42>>::value; }
