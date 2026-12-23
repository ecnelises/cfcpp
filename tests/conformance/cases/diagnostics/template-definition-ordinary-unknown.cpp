/* cf-test
purpose = "Reject a static data definition missing its declaration."
clauses = ["class.static.data"]
mode = "diagnose"
code = "E.member.definition"
*/
struct X {};
int X::i = 42; // cf-fail
