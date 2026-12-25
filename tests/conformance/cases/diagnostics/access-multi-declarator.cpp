/* cf-test
purpose = "Each declarator in the same declaration must have access to the leading type"
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Table {
  using Key = int;
  static Key n;
};
Table::Key Table::n = 42, other = 0; // cf-fail
