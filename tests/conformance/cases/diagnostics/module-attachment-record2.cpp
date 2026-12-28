/* cf-test
purpose = "Reject completion of a named module class in a linkage specification."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_record2;
struct A;
extern "C++" {
struct A { // cf-fail
  int n;
};
}
