/* cf-test
purpose = "Iterator pairs deduce the element type and integer arguments still select the fill constructor."
clauses = ["vector.cons","over.match.class.deduct"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  int a[]={2,20,20};
  std::vector v(a,a+3);
  static_assert(std::is_same_v<decltype(v), std::vector<int>>);
  std::vector<int> w(3,14);
  if(v.size()!=3 || w.size()!=3 || w[2]!=14) return 1;
  return v[0]+v[1]+v[2];
}
