/* cf-test
purpose = "A simple requirement recognizes a named explicit conversion function."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
template <class T>
concept Has = requires(T &t) { t.operator int(); };
struct X {
  explicit operator int() const { return 42; }
};
static_assert(Has<X>);
int main() { return 42; }
