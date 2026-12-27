/* cf-test
purpose = "A global qualifier bypasses a function template parameter with the same name."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_qualified_reference;
static int secret;
export template <class T> inline int visible(T secret) {
  return ::secret; // cf-fail
}
