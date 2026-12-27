/* cf-test
purpose = "Construct initializer_list through a single braced argument, a copied list or a conversion function, and preserve the empty list."
clauses = ["dcl.init", "dcl.init.list", "support.initlist", "over.match.ctor"]
mode = "run"
result = 42
*/
#include <initializer_list>
using List = std::initializer_list<int>;
struct Source {
  List values;
  operator List() const { return values; }
};
int sum(List values) {
  int total = 0;
  for (int x : values) total += x;
  return total;
}
int main() {
  List empty({});
  List first{10, 11};
  List copy(first);
  Source source{copy};
  List converted(source);
  if (empty.size() || converted.begin() != first.begin()) return 1;
  return sum(converted) + sum(List({7, 14}));
}
