/* cf-test
purpose = "Check access to the rollback deallocation function."
clauses = ["expr.new","class.access"]
mode = "diagnose"
code = "E.member.access"
*/
#include <new>
#include <cstdlib>
class S {
  void operator delete(void *);
};
void f() { new S; } // cf-fail
