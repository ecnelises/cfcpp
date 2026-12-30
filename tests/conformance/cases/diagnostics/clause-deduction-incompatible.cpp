/* cf-test
purpose = "An overloaded function must match the deduced pointer type."
clauses = ["dcl.type.auto.deduct", "over.over"]
mode = "diagnose"
code = "E.overload.address"
*/
#include <initializer_list>
int f(int);
int f(double);
int g(const char *);
int main() {
  auto items = {f, g}; // cf-fail
  return 42;
}
