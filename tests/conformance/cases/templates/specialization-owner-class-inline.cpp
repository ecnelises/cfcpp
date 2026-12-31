/* cf-test
purpose = "Specialize a class in the parent of an inline namespace."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
inline namespace N {
template<class T> struct Value {
  static constexpr int n = 0;
};
template<class T> constexpr int get() { return Value<T>::n; }
} // namespace N
template<class T> struct Value<T *> {
  static constexpr int n = 42;
};
int main() { return N::get<int *>() + N::Value<int *>::n - 42; }
