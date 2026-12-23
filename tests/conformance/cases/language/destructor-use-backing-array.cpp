/* cf-test
purpose = "Destroy the temporary array backing a local initializer list."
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
int main() {
  {
    std::initializer_list<X<int>> il = {20, 22};
  }
  return total;
}
