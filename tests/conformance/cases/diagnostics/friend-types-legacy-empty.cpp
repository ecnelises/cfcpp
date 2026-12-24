/* cf-test
purpose = "Apply the version check even to empty friend packs."
clauses = ["class.friend", "temp.variadic"]
mode = "diagnose"
code = "E.version"
years = [20, 23]
*/
template <class... T> class X {
  friend T...; // cf-fail
};
X<> x;
