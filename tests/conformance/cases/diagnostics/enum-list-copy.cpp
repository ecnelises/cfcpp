/* cf-test
purpose = "Copy-list-initialization does not allow integer conversion to a fixed enum."
clauses = ["dcl.enum","dcl.init.list"]
mode = "diagnose"
code = "E.type.conversion"
*/
enum class E : int {};
int main() {
  E e = {42}; // cf-fail
}
