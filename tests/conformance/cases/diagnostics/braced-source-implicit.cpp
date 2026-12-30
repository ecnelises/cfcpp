/* cf-test
purpose = "Diagnose competing implicit conversions to the constructor argument and the copy source."
clauses = ["over.match.list", "over.ics.list"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct Key {
  Key(int);
};
struct Row {
  Row(Key);
};
Row row({1}); // cf-fail
