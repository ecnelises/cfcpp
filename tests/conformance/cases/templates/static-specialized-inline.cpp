/* cf-test
purpose = "Accept an independently inline member specialization."
clauses = ["temp.expl.spec", "dcl.inline"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> inline int X::n = 42;
int main() { return X::n; }
