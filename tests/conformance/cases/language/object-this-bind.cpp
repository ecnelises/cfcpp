/* cf-test
purpose = "Bind the object reference as the first argument of an ordinary function pointer"
clauses = ["dcl.fct","func.bind.partial"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <functional>
struct S {
  int x;
  int f(this S &s, int k) {
    s.x += k;
    return s.x;
  }
};
int main() {
  S a{40};
  auto f = std::bind_front(&S::f, std::ref(a));
  return f(2);
}
