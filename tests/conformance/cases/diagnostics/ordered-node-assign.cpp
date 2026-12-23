/* cf-test
purpose = "Reject copy assignment of detached map node handles."
clauses = ["container.node.cons"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <map>
void f(std::map<int, int> &m) {
  auto h = m.extract(1);
  auto i = m.extract(2);
  h = i; // cf-fail
}
