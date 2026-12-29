/* cf-test
purpose = "Keep a complete qualified operator-function-id in the selected primary."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
namespace L {
template<class T> int operator+(const T &a, int b) { return a.n + b; }
} // namespace L
class X {
  int n = 41;
  template<class U> friend int L::operator+(const U &, int);
};
int main() { return L::operator+(X{}, 1); }
