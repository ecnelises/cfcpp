/* cf-test
purpose = "Combine member type lookup with a qualified pointer in an imported constant parameter."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_member_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_member_pointer;
struct Num {
  using type = int;
};
inline constexpr int a = 42;
int main() { return x<Num, &a>; }
