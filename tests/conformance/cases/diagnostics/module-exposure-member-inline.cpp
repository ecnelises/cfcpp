/* cf-test
purpose = "Reject the exposure of a TU-local function in an explicitly inline member of a named module."
clauses = ["basic.link", "dcl.inline", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_inline_member;
static int hidden(int n) { return n + 2; }
export struct Entry {
  inline int value(int n) const { return hidden(n); } // cf-fail
};
