/* cf-test
purpose = "Extract a pointer to a const member function"
clauses = ["meta.reflection.extract"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int n;
  constexpr int f(int a) const { return a + n; }
};
constexpr auto p = extract<int (X::*)(int) const>(^^X::f);
int main() {
  X a{20};
  return (a.*p)(22);
}
