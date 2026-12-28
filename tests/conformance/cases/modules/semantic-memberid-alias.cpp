/* cf-test
purpose = "Resolve the receiver's nested type as an explicit template argument."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_alias;
struct Target {
  using value_type = int;
  template<class T> constexpr int get() const { return sizeof(T) + 38; }
};
int main() {
  Target x;
  return eval(x);
}
