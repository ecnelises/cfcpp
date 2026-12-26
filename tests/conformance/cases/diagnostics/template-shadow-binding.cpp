/* cf-test
purpose = "Each structured binding introduces a name in the template body."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> void unpack(T value) {
  auto [first, T] = value; // cf-fail
}
