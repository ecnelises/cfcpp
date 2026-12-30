/* cf-test
purpose = "Reject a nonconstant element in the backing array of a constinit member."
clauses = ["dcl.init.list", "dcl.constinit"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <initializer_list>
int get() { return 42; }
struct A {
  std::initializer_list<int> v;
};
constinit A a{{1, get()}}; // cf-fail
int main() { return a.v.begin()[1]; }
