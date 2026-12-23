/* cf-test
purpose = "Require the first allocation parameter to be size_t."
clauses = ["basic.stc.dynamic.allocation"]
mode = "diagnose"
code = "E.new.signature"
*/
#include <new>
#include <cstdlib>
struct S {
  void *operator new(int); // cf-fail
};
