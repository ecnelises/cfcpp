/* cf-test
purpose = "A repeated deduced parameter is more specialized than an overload with a non-deduced decltype alias."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
struct Value {};
Value operator+(Value, Value);
template <class T> using D = decltype(T{} + T{});
template <class T> int f(const T &, const T &) { return 42; }
template <class T> int f(const T &, const D<T> &) { return 2; }
template <class T> int f(const D<T> &, const T &) { return 3; }
int main() {
  Value x;
  return f(x, x);
}
