/* cf-test
purpose = "Destroy an exception object after its handler."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  ~X() { total += n; }
};
int main() {
  try {
    throw X<int>{42};
  } catch (const X<int> &) {
  }
  return total;
}
