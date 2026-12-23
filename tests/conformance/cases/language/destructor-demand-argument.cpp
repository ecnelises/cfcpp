/* cf-test
purpose = "Destroy a parameter initialized from a braced list."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  ~X() { total += n; }
};
void run(X<int> x) {}
int main() {
  run({42});
  return total;
}
