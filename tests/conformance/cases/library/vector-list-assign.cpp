/* cf-test
purpose = "An initializer list selects vector's list assignment overload."
clauses = ["vector.cons","over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
int main() {
  std::vector<int> v{3};
  v={2,4,36};
  return v[0]+v[1]+v[2];
}
