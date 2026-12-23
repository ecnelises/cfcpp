/* cf-test
purpose = "Destroy the array backing an initializer list argument."
clauses = ["dcl.init.list","class.temporary"]
mode = "run"
result = 42
hosted = true
*/
int total;
template <class T> struct X {
  int n;
  X(int i) : n(i) {}
  ~X() { total += n; }
};
#include <initializer_list>
void f(std::initializer_list<X<int>> xs) { total += int(xs.size()); }
int main() {
  f({19, 21});
  return total;
}
