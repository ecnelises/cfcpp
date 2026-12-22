/* cf-test
purpose = "An rvalue array supplies xvalues to each array element initializer."
clauses = ["array.creation"]
mode = "run"
result = 42
*/
#include <array>
#include <utility>
struct M {
  int x;
  M(int n):x(n){}
  M(const M&)=delete;
  M(M&& a):x(std::exchange(a.x,0)){}
};
int main() {
  M a[]{10,32};
  auto b=std::to_array(std::move(a));
  return a[0].x==0 && a[1].x==0 ? b[0].x+b[1].x : 1;
}
