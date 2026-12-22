/* cf-test
purpose = "Signed zeros hash equally both for binary32 and binary64"
clauses = ["unord.hash","hash.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  std::hash<float> h;
  std::hash<double> g;
  return h(0.0f) == h(-0.0f) && g(0.0) == g(-0.0) ? 42 : 0;
}
