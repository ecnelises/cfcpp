/* cf-test
purpose = "Round trip a scoped enum through a reference to its underlying type."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
enum class E : unsigned { val = 42 };
int main() {
  E x = E::val;
  auto &r = (unsigned &)x;
  return &(E &)r == &x ? 42 : 1;
}
