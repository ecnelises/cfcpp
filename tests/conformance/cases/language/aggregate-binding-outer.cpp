/* cf-test
purpose = "Extend a constant aggregate and its nested scalar through an enclosing reference."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct R {
  const int &n;
};
constexpr const R &r = R{42};
static_assert(r.n == 42);
int main() { return r.n; }
