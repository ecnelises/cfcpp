/* cf-test
purpose = "Free erase and erase_if report the removal counts and preserve the relative order of retained elements."
clauses = ["vector.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
int main() {
  std::vector<int> v{2,32,2,10,3};
  auto n=std::erase(v,2);
  auto m=std::erase_if(v,[](int x){return x<9;});
  if(n!=2 || m!=1 || v.size()!=2 || v[0]!=32) return 1;
  return v[0]+v[1];
}
