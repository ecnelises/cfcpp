/* cf-test
purpose = "Evaluate a dependent member template call during constant evaluation."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_constexpr.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_constexpr;
struct Target {
  template<class T> constexpr int get() const { return sizeof(T) + 38; }
};
constexpr Target x{};
static_assert(eval(x) == 42);
int main() { return eval(x); }
