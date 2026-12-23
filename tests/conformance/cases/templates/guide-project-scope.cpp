/* cf-test
purpose = "Resolve nondependent types in the namespace of an alias declaration."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
template <class T, class V> struct Pair {
  T first;
  V second;
  Pair(T x, V y) : first(x), second(y) {}
};
namespace lib {
struct Number {
  int n;
};
template <class T> using First = Pair<Number, T>;
} // namespace lib
int main() {
  lib::First x(lib::Number{40}, 2);
  return x.first.n + x.second;
}
