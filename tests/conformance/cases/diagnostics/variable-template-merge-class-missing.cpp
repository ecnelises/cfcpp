/* cf-test
purpose = "A qualified definition needs a matching member declaration."
clauses = ["class.static.data", "temp.mem"]
mode = "diagnose"
code = "E.member.definition"
*/
struct X {};
template<class T> T X::v = 42; // cf-fail
int main() { return 42; }
