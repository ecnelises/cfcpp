/* cf-test
purpose = "An empty structured binding pack still binds its identifier."
clauses = ["temp.local", "dcl.struct.bind"]
mode = "diagnose"
code = "E.template.shadow"
years = [26]
*/
template<class T> int count(T value) {
  auto [only, ...T] = value; // cf-fail
  return sizeof...(T);
}
