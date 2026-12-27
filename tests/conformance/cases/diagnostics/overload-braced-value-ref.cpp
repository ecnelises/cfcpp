/* cf-test
purpose = "Adding top-level const when binding a single braced lvalue cannot prefer the value overload."
clauses = ["over.ics.list", "over.ics.rank", "over.ics.ref"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
void pick(int);
void pick(const int &);
void use(int i) { pick({i}); } // cf-fail
