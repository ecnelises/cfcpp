/* cf-test
purpose = "A return statement with a braced integer uses copy-list-initialization."
clauses = ["dcl.enum","dcl.init.list"]
mode = "diagnose"
code = "E.type.conversion"
*/
enum class E : int {};
E make() {
  return {42}; // cf-fail
}
