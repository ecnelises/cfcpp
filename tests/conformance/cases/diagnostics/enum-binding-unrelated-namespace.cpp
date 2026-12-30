/* cf-test
purpose = "Require an enclosing namespace for the definition."
clauses = ["dcl.enum"]
mode = "diagnose"
code = "E.enum.name"
*/
struct A {
  enum E : int;
};
namespace N {
enum A::E : int { v = 42 }; // cf-fail
}
int main() { return 42; }
