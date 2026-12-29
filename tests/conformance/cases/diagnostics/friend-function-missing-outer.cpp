/* cf-test
purpose = "A qualified friend cannot create a function even in its enclosing namespace."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
struct X {
  friend int L::f(); // cf-fail
};
} // namespace L
int main() { return 42; }
