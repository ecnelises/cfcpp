/* cf-test
purpose = "Bind an enclosing type parameter to a dependent member template."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_type.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_type;
struct Target {
  template<class T> constexpr int get() const { return sizeof(T) + 38; }
};
int main() {
  Target x;
  return eval(x, 1);
}
