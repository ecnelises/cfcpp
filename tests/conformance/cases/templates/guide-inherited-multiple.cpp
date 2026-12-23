/* cf-test
purpose = "Choose the inherited specialization in the presence of another base of the same template."
clauses = ["over.match.class.deduct", "temp.local"]
mode = "run"
result = 42
years = [23, 26]
*/
template <class T> struct Base {
  T n{};
  Base() = default;
  Base(T v) : n(v) {}
};
template <class T> struct D : Base<T>, Base<int> {
  using Base<T>::Base;
  int get() { return Base<T>::n; }
};
int main() {
  D d(short(42));
  return d.get();
}
