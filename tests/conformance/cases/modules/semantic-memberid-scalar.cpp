/* cf-test
purpose = "Bind a built-in type argument on a dependent member template."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_scalar.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_scalar;
struct Target {
  template<class T> constexpr int get() const { return sizeof(T) + 38; }
};
int main() {
  Target x;
  return eval(x);
}
