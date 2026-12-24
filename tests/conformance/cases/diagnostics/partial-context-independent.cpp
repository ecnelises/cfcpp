/* cf-test
purpose = "An independent second type does not break a tie with a non-deduced operand."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct Value {};
Value operator+(Value, Value);
template <class T> using D = decltype(T{} + T{});
template <class T, class U> int f(const T &, const U &) { return 42; }
template <class T> int f(const T &, const D<T> &) { return 2; }
int main() {
  Value x;
  return f(x, x); // cf-fail
}
