/* cf-test
purpose = "Find a private enumerator in the initializer's class scope."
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
  enum E { v = 42 };

public:
  static int n;
};
using X = A<int>;
template<> int X::n = v;
int main() { return X::n; }
