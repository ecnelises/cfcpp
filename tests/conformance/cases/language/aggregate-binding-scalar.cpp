/* cf-test
purpose = "Use a const scalar temporary through a constexpr aggregate reference member."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct R {
  const int &x;
};
constexpr R r{42};
static_assert(r.x == 42);
int main() { return r.x; }
