/* cf-test
purpose = "A reference wrapper remains stored for later conversion to a mutable reference"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
void add(int &x, int n) { x += n; }
int main() {
  int x = 39;
  std::bind_front(add, std::ref(x))(3);
  return x;
}
