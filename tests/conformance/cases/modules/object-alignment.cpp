/* cf-test
purpose = "A definition in the implementation unit repeats the alignment of the imported declaration."
clauses = ["module.import", "dcl.align"]
mode = "diagnose"
code = "E.align.redeclaration"
units = ["units/counters.cppm"]
*/
module counters;
namespace meter {
  alignas(8) int delta = 2; // cf-fail
}
