/* cf-test
purpose = "Reject a friend pack before C++26."
clauses = ["class.friend", "temp.variadic"]
mode = "diagnose"
code = "E.version"
years = [20, 23]
*/
template <class... T> class X {
  friend T...; // cf-fail
};
X<int> x;
