/* cf-test
purpose = "Require void pointer as the allocation function result."
clauses = ["basic.stc.dynamic.allocation"]
mode = "diagnose"
code = "E.new.signature"
*/
#include <new>
#include <cstdlib>
struct S {
  int *operator new(std::size_t); // cf-fail
};
