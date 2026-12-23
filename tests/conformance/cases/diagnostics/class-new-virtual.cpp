/* cf-test
purpose = "Class allocation functions cannot be virtual."
clauses = ["class.free"]
mode = "diagnose"
code = "E.virtual.member"
*/
#include <new>
#include <cstdlib>
struct S {
  virtual void *operator new(std::size_t); // cf-fail
};
