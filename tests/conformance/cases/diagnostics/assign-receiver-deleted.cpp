/* cf-test
purpose = "A deleted overload on a better receiver cannot be skipped in favor of a viable const receiver."
clauses = ["class.copy.assign", "over.ics.rank"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct Cell {
  void operator=(const Cell&) = delete;
  void operator=(const Cell&) const;
};
struct Row { Cell c; };
void copy(Row& a, const Row& b) {
  a = b; // cf-fail
}
