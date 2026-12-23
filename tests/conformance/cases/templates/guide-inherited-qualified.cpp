/* cf-test
purpose = "Retain the namespace of a selected constructor when two bases have the same class name."
clauses = ["over.match.class.deduct", "class.qual"]
mode = "run"
result = 42
years = [23, 26]
*/
namespace a {
template <class T> struct Base {
  T n{};
  Base(T v) : n(v) {}
};
} // namespace a
namespace b {
template <class T> struct Base {
  Base() = default;
  Base(T v) {}
};
} // namespace b
template <class T> struct D : a::Base<T>, b::Base<T> {
  using a::Base<T>::Base;
  int get() { return a::Base<T>::n; }
};
int main() {
  D d(short(42));
  return d.get();
}
