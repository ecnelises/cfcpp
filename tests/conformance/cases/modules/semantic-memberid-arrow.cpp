/* cf-test
purpose = "Form a member template-id through a dependent pointer."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_arrow.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_arrow;
struct Target {
  template<class T> constexpr int get() const { return sizeof(T) + 38; }
};
int main() {
  Target x;
  return eval(&x);
}
