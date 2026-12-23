/* cf-test
purpose = "Return the original mapped value and rejected map node on a duplicate."
clauses = ["container.insert.return"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> x{{3, 20}}, y{{3, 22}};
  auto r = x.insert(y.extract(3));
  return !r.inserted && r.node ? r.position->second + r.node.mapped() : 0;
}
