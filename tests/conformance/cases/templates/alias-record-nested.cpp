/* cf-test
purpose = "A nested alias and its class template-id name the same specialization."
clauses = ["temp.alias", "temp.arg.type"]
mode = "run"
result = 42
*/
template<class T> struct Box { T value; };
template<class U> using Cell = Box<U>;
template<class V> using Nested = Cell<Box<V>>;
template<class T> using Nested = Box<Box<T>>;
int main() {
  Nested<int> a{{42}};
  Box<Box<int>> &b = a;
  return b.value.value;
}
