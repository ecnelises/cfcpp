/* cf-test
purpose = "Apply dependent template and function parameter defaults to an imported member call."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_defaults.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_defaults;
struct Target {
  template<class T, class U = T, int N = sizeof(U)>
  constexpr int run(int v = 38) {
    return v + N;
  }
};
int main() {
  Target x;
  return eval(x);
}
