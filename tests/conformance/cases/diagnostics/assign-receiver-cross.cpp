/* cf-test
purpose = "A better object binding and a better source binding in different candidates leave member assignment ambiguous."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct Cell {
  void operator=(const Cell&);
  void operator=(Cell&) const;
};
struct Row { mutable Cell c; };
void copy(Row& a, const Row& b) {
  a = b; // cf-fail
}
