/* cf-test
purpose = "A local declaration ceases to hide the module's internal object at the end of its block."
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_block_reference;
static int secret;
export template <class T> inline int visible(T t) {
  { int secret = 42; }
  return secret; // cf-fail
}
