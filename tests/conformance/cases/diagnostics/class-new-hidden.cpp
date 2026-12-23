/* cf-test
purpose = "Hide all global allocation overloads during class lookup."
clauses = ["expr.new","class.free"]
mode = "diagnose"
code = "E.new.overload"
*/
#include <new>
#include <cstdlib>
struct S {
  void *operator new(std::size_t, int);
};
void f() { new S; } // cf-fail
