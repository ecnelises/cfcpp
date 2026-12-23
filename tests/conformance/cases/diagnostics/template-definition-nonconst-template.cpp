/* cf-test
purpose = "Reject an in-class initializer for a non-const non-inline static member."
clauses = ["class.static.data"]
mode = "diagnose"
code = "E.member.initializer"
*/
template <class T> struct X {
  static T n = 42; // cf-fail
};
X<int> x;
