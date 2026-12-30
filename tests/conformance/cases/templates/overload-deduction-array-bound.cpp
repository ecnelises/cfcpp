/* cf-test
purpose = "Deduce an array bound from a nested callback reference."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
int f(int (&a)[2]) { return a[0] + a[1]; }
void f(int);
template<int N> int g(int (*p)(int (&)[N])) {
  int a[2] = {40, 2};
  return p(a);
}
int main() { return g(f); }
