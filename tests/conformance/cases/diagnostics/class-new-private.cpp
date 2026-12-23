/* cf-test
purpose = "Check access to the allocation function."
clauses = ["expr.new","class.access"]
mode = "diagnose"
code = "E.member.access"
*/
#include <new>
#include <cstdlib>
class S {
  void *operator new(std::size_t);
};
void f() { new S; } // cf-fail
