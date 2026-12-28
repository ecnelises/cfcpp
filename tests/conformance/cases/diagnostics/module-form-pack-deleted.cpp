/* cf-test
purpose = "Reject an unevaluated call to a deleted specialization in a pack expansion."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_deleted.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_deleted;
struct Target {
  template<class U> U leaf() = delete;
  template<class... U> int run();
};
int main() {
  Target x;
  return eval<int>(x); // cf-fail
}
