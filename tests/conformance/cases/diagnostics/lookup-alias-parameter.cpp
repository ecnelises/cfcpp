/* cf-test
purpose = "A declarator after a local type alias still binds a name in the enclosing template."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<int N> struct Box {
  using Value = decltype(N);
  Value N; // cf-fail
};
