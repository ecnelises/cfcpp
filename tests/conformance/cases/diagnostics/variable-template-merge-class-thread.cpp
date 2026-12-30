/* cf-test
purpose = "A definition must retain the member's thread storage duration."
clauses = ["class.static.data", "dcl.stc"]
mode = "diagnose"
code = "E.decl.thread"
*/
struct X {
  template<class T> static thread_local T v;
};
template<class T> T X::v = 42; // cf-fail
int main() { return 42; }
