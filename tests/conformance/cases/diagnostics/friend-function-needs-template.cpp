/* cf-test
purpose = "A template-id cannot designate an ordinary function."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
int f(int);
}
struct X {
  friend int L::f<>(int); // cf-fail
};
int main() { return 42; }
