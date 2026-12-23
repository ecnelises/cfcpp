/* cf-test
purpose = "Check a default before instantiating a partial specialization constraint."
clauses = ["temp.param", "temp.constr", "temp.type"]
mode = "run"
result = 42
*/
template <class T> struct Valid {
  static_assert(sizeof(T) != 1);
  static constexpr bool value = true;
};
template <class T, class U = T> struct Box {
  int n = 2;
};
template <class T>
  requires(Valid<T>::value)
struct Box<T> {
  int n = 40;
};
int main() { return Box<char, int>{}.n + Box<int>{}.n; }
