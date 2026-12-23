/* cf-test
purpose = "Return the new iterator and success flag on unique insertion."
clauses = ["set.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
int main() {
  std::set<int> s;
  auto a = s.insert(20);
  auto b = s.emplace(22);
  return a.second && b.second ? *a.first + *b.first : 1;
}
