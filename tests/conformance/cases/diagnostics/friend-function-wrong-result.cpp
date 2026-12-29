/* cf-test
purpose = "A matching parameter list cannot mask a different return type."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.sema"
*/
namespace L {
long f(int);
}
namespace B {
class X {
  friend int L::f(int); // cf-fail
};
} // namespace B
int main() { return 42; }
