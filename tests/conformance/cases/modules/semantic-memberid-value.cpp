/* cf-test
purpose = "Evaluate an explicit non-type template argument in the provider context."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_value.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_value;
struct Target {
  template<int V> constexpr int read() { return V; }
};
int main() {
  Target x;
  return eval<40>(x);
}
