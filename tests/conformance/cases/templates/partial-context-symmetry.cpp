/* cf-test
purpose = "Order candidates the same way for mutable, const and temporary arguments."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
struct Value {};
Value operator+(Value, Value);
template <class T> int choose(const T &, const decltype(T{} + T{}) &) {
  return 1;
}
template <class T> int choose(const T &, const T &) { return 14; }
int main() {
  Value x;
  const Value y;
  return choose(x, x) + choose(y, x) + choose(y, Value{});
}
