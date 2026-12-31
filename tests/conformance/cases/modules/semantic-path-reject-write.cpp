/* cf-test
purpose = "Reject writes to a const reference deduced from an explicitly qualified base member."
clauses = ["module.import", "expr.ref", "dcl.spec.auto"]
mode = "diagnose"
units = ["units/semantic_path_reject_write.cppm"]
code = "E.type.modify"
*/
import semantic_path_reject_write;

struct Base {
  int n;
};
struct D : Base {};
int main() {
  D d{};
  from(d) = 42; // cf-fail
}
