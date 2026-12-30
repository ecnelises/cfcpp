/* cf-test
purpose = "Do not rank different conversion functions by their return types."
clauses = ["over.built", "over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct C {
  operator double() const { return 1; }
  operator int() const { return 42; }
};
int main() { return int(+C{}); } // cf-fail
