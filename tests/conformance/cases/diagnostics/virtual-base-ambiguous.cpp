/* cf-test
purpose = "A mixed virtual and non-virtual root makes the conversion ambiguous."
clauses = ["class.mi","conv.ptr"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct V {
  int n;
};
struct X : virtual V {};
struct Y : V {};
struct D : X, Y {};
V *up(D *d) { return d; } // cf-fail
