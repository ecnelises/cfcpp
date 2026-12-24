/* cf-test
purpose = "Reject an unexpanded pack in a friend declaration."
clauses = ["class.friend", "temp.variadic"]
mode = "diagnose"
code = "E.template.pack"
years = [26]
*/
template <class... T> class X {
  friend T; // cf-fail
};
X<int> x;
