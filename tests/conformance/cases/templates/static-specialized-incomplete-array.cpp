/* cf-test
purpose = "Complete an array member using its specialized initializer."
clauses = ["temp.expl.spec", "dcl.array"]
mode = "run"
result = 42
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  static int n[];
};
using X = A<int>;
template<> int X::n[] = {20, 22};
int main() { return X::n[0] + X::n[1]; }
