/* cf-test
purpose = "An expanded call to a deleted member template cannot satisfy the requirement."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_deleted.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_call_pack_deleted;
struct Target {
  template<class... T> int run() = delete;
};
int main() {
  Target x;
  return eval(x, 1); // cf-fail
}
