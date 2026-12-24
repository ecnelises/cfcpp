/* cf-test
purpose = "Keep a class argument default out of the parameter scope."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [20, 23, 26]
*/
template <class = char> struct Box {};
template <template <class> class C> struct X {
  C<> n; // cf-fail
};
X<Box> x;
