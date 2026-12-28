/* cf-test
purpose = "Two alternatives that both remove noexcept remain indistinguishable under CWG 2815."
clauses = ["over.ics.ref", "over.ics.rank", "conv.fctptr"]
years = [26]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
int read(int n) noexcept { return n; }
void select(int (&)(int));
void select(int (*)(int));
void test() { select(read); } // cf-fail
