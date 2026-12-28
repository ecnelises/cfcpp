/* cf-test
purpose = "Preserve an explicit reference type across the module boundary."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_reference.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_reference;
struct Target {
  template<class T> int run() {
    int n = 40;
    T ref = n;
    ref += 2;
    return n;
  }
};
int main() {
  Target x;
  return eval(x);
}
