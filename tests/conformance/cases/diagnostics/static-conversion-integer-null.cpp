/* cf-test
purpose = "Only a null pointer constant can initialize nullptr_t from an integer."
clauses = ["expr.static.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.static"
*/
using N = decltype(nullptr);
N g() {
  return static_cast<N>(1); // cf-fail
}
