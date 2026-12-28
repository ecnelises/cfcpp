/* cf-test
purpose = "Reject completion of a global class in the named module."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_record;
extern "C++" {
struct A;
}
struct A { // cf-fail
  int n;
};
