/* cf-test
purpose = "Define a specialized static member of a written class template-id."
clauses = ["temp.expl.spec", "class.static.data"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  static int n;
};
template<> int O<int>::n = 42;
int main() { return O<int>::n; }
