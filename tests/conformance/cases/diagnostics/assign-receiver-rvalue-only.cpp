/* cf-test
purpose = "An rvalue-qualified assignment alone cannot assign a member subobject."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct Cell {
  void operator=(const Cell&) &&;
};
struct Row { Cell c; };
void copy(Row& a, const Row& b) {
  a = b; // cf-fail
}
