/* cf-test
purpose = "A cv-qualified scalar pointer cannot deduce the list specialization."
clauses = ["module.import", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_nested_args_bad_qual.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_nested_args_bad_qual;
int main() {
  return f((const volatile int *)nullptr); // cf-fail
}
