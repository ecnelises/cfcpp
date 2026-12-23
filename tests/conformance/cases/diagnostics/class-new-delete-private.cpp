/* cf-test
purpose = "Check access to the class deallocation function."
clauses = ["expr.delete","class.access"]
mode = "diagnose"
code = "E.member.access"
*/
#include <new>
#include <cstdlib>
class S {
  void operator delete(void *);
};
void f(S *p) { delete p; } // cf-fail
