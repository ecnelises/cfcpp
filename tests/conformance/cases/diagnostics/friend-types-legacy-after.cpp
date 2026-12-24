/* cf-test
purpose = "Reject an empty expansion following a fixed friend before C++26."
clauses = ["class.friend", "temp.variadic"]
mode = "diagnose"
code = "E.version"
years = [20, 23]
*/
struct A;
template <class... T> class X {
  friend A, T...; // cf-fail
};
X<> x;
