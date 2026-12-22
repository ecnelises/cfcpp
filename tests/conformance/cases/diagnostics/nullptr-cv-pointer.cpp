/* cf-test
purpose = "A null pointer constant cannot select between void pointer qualifications"
clauses = ["over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
void choose(void *);
void choose(const void *);
void f() { choose(nullptr); } // cf-fail
