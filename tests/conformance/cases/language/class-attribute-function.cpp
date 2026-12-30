/* cf-test
purpose = "Preserve a noreturn function declaration alongside a class definition."
clauses = ["class.pre", "dcl.attr.noreturn"]
mode = "run"
result = 42
*/
[[noreturn]] void fail() { throw 1; }
struct X {};
int main() { return 42; }
