/* cf-test
purpose = "Preserve a nested type template from the defining module despite a shadowing importer."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_nested;
template<class T> struct Tag {
  int n;
};
struct Target {
  template<class T> int get() { return sizeof(T) + 41; }
};
int main() {
  Target x;
  return eval(x, 1);
}
