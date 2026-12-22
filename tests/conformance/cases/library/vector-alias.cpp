/* cf-test
purpose = "An element passed by const reference to append or resize is read before its storage can be invalidated."
clauses = ["vector.modifiers","vector.capacity"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <vector>
int main() {
  std::vector<std::string> v;
  v.emplace_back("abc");
  v.push_back(v[0]);
  v.resize(v.capacity()+2, v[1]);
  v.front()[0]='x';
  return v[1]=="abc" && v.back()=="abc" && v.front()=="xbc" ? 42 : 1;
}
