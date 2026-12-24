/* cf-test
purpose = "Reflect an alias specialization separately from its target"
clauses = ["expr.reflect", "basic.splice"]
mode = "run"
result = 42
years = [26]
*/
template <class T> using Ptr = T *;
constexpr auto v = ^^Ptr<int>;
static_assert(v != ^^int *);
int main() { return 42; }
