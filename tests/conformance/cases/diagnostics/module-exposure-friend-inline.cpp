/* cf-test
purpose = "Check a named module friend definition that explicitly requests inline against TU-local exposure rules."
clauses = ["basic.link", "class.friend", "dcl.inline"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_inline_friend;
static int hidden(int n) { return n + 2; }
export struct Entry {
  friend inline int value(Entry, int n) { return hidden(n); } // cf-fail
};
