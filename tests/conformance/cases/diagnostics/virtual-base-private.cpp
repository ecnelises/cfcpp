/* cf-test
purpose = "An inaccessible virtual base cannot be used for an implicit conversion."
clauses = ["conv.ptr","class.access.base"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct V {
  int n;
};
class A : virtual V {};
V *up(A *a) { return a; } // cf-fail
