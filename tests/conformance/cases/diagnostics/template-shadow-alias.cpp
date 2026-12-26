/* cf-test
purpose = "A nested type alias cannot hide an enclosing constant parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<int N> struct Box {
  using N = int; // cf-fail
};
