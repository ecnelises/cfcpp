/* cf-test
purpose = "Order constrained member templates with a fixed explicit type."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_ordered.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_ordered;
struct Target {
  template<class U> int run(int) { return 1; }
  template<class U>
    requires(sizeof(U) == 4)
  int run(int n) {
    return n + 30;
  }
};
int main() {
  Target x;
  return eval(x);
}
