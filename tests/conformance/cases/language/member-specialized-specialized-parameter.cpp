/* cf-test
purpose = "Substitute a constructor parameter type when matching a specialization."
clauses = ["class.qual", "temp.expl.spec"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  int n;
  O(T i) : n(i) {}
};
using Y = O<int>;
template<> Y::O(int i) : n(i + 1) {}
int main() { return Y{41}.n; }
