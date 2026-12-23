/* cf-test
purpose = "Bind a live list object when enclosed in braces."
clauses = ["over.ics.list","dcl.init.ref"]
mode = "run"
result = 42
*/
#include <initializer_list>
int f(std::initializer_list<int> &l) { return l.size() * 21; }
int main() {
  std::initializer_list<int> l = {20, 22};
  return f({l});
}
