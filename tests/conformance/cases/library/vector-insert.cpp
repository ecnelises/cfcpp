/* cf-test
purpose = "With sufficient capacity insertion preserves references preceding the insertion and returns the first inserted iterator."
clauses = ["vector.modifiers","vector.capacity"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
int main() {
  std::vector<int> v{8,10};
  v.reserve(9);
  int* old=&v[0];
  auto p=v.insert(v.begin()+1,{4,10,10});
  if (&v[0]!=old || p!=v.begin()+1 || v.size()!=5) return 1;
  return v[0]+p[0]+p[1]+p[2]+v[4];
}
