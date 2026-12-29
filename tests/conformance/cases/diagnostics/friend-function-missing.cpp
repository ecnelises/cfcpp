/* cf-test
purpose = "A qualified friend cannot introduce a new namespace function."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {}
namespace B {
struct X {
  friend int L::f(); // cf-fail
};
} // namespace B
int main() { return 42; }
