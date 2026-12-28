/* cf-test
purpose = "Mix type and integer template arguments in an imported member call."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_args.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_args;
struct Target {
  template<class T, int N> constexpr int read(int m) { return T(m * N); }
};
int main() {
  Target x;
  return eval(x);
}
