/* cf-test
purpose = "Select the innermost language and restore the enclosing C specification after a braced group."
clauses = ["dcl.link", "temp.pre"]
mode = "run"
result = 42
*/
extern "C" {
int f(int n) { return n + 1; }
extern "C++" {
template<class T> T inc(T n) { return n + 1; }
double f(double x) { return x * 2; }
}
int total;
}
namespace value {
extern "C" int total;
}
int main() {
  total = int(f(20.0));
  return inc(f(value::total));
}
