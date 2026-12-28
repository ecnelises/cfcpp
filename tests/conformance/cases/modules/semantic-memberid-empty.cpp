/* cf-test
purpose = "Preserve a written empty template argument list on a mixed member overload set."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_empty;
struct Target {
  int run(int) { return 1; }
  template<class T> int run(T v) { return v; }
};
int main() {
  Target x;
  return eval(x);
}
