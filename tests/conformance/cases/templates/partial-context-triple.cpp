/* cf-test
purpose = "Select the fully deduced overload ahead of either non-deduced context for three arguments."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
struct X {};
template <class T> using D = decltype(T{});
template <class T> int f(const T &, const T &, const T &) { return 42; }
template <class T> int f(const T &, const D<T> &, const T &) { return 1; }
template <class T> int f(const T &, const T &, const D<T> &) { return 2; }
int main() {
  X x;
  return f(x, x, x);
}
