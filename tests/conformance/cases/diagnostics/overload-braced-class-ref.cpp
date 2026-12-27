/* cf-test
purpose = "A braced lvalue of the target aggregate gives exact matches for both const reference and value parameters."
clauses = ["over.ics.list", "over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {};
void pick(X);
void pick(const X &);
void use(X i) { pick({i}); } // cf-fail
