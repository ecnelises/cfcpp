/* cf-test
purpose = "Reject a non-pointer among expanded pointer patterns."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_parameter_list_bad_ptr.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_parameter_list_bad_ptr;
int main() {
  return f(List<int *, short>{}); // cf-fail
}
