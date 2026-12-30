/* cf-test
purpose = "Initialize a specialized member of pointer type."
clauses = ["temp.expl.spec", "dcl.init"]
mode = "run"
result = 42
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  static int *n;
};
using X = A<int>;
template<> int *X::n = &value;
int main() { return *X::n; }
