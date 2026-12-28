/* cf-test
purpose = "Expand a function parameter pack into a member template call."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_argpack.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_argpack;
struct Target {
  template<class T, class... U> int run(U... u) { return (u + ... + 0); }
};
int main() {
  Target x;
  return eval(x, 2, 5, 35);
}
