/* cf-test
purpose = "Destroy a discarded indirect call result."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  ~X() { total += n; }
};
X<int> make() { return {42}; }
int main() {
  auto p = &make;
  p();
  return total;
}
