/* cf-test
purpose = "A const class member cannot call a non-const assignment operator."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct Cell {
  void operator=(const Cell&);
};
struct Row { const Cell c; };
void copy(Row& a, const Row& b) {
  a = b; // cf-fail
}
