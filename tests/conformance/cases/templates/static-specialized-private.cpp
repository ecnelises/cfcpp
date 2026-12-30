/* cf-test
purpose = "Define a private static specialization in its member context."
clauses = ["temp.expl.spec", "class.access"]
mode = "run"
result = 42
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
private:
  static int n;

public:
  static int f() { return n; }
};
using X = A<int>;
template<> int X::n = 42;
int main() { return X::f(); }
