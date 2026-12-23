/* cf-test
purpose = "Reject a default argument for the mandatory size."
clauses = ["basic.stc.dynamic.allocation"]
mode = "diagnose"
code = "E.new.signature"
*/
#include <new>
#include <cstdlib>
struct S {
  void *operator new(std::size_t n = 4); // cf-fail
};
