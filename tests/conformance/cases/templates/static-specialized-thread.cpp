/* cf-test
purpose = "Define a thread-local static member specialization."
clauses = ["temp.expl.spec", "basic.stc.thread"]
mode = "run"
result = 42
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  static thread_local int n;
};
using X = A<int>;
template<> thread_local int X::n = 42;
int main() { return X::n; }
