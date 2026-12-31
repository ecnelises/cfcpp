/* cf-test
purpose = "Retain explicit specialization in an enclosing inline namespace set."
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
template<> struct Value<int *> {
  static constexpr int n = 42;
};
int main() { return N::get<int *>() + N::Value<int *>::n - 42; }
