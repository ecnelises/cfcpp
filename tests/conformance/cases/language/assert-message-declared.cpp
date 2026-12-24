/* cf-test
purpose = "Check a successful assertion without odr-using the data accessor."
clauses = ["dcl.pre", "expr.context"]
mode = "run"
result = 42
years = [26]
*/
struct M {
  constexpr int size() const { return 2; }
  const char *data() const;
};
static_assert(true, M{});
int main() { return 42; }
