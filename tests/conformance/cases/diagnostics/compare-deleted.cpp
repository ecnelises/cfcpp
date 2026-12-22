/* cf-test
purpose = "A defaulted comparison with a reference data member is defined as deleted."
clauses = ["class.compare.default"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Ref {
  int& x;
  bool operator==(const Ref&) const = default;
};
bool eq(Ref a, Ref b) { return a==b; } // cf-fail
