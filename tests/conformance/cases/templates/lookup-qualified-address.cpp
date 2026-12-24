/* cf-test
purpose = "Taking a dependent function address cannot reopen a qualified overload set"
clauses = ["temp.res", "over.over"]
mode = "run"
result = 42
*/
namespace N {
template <class T> int pick(T) { return 42; }
}
template <class T> int run(T x) {
  int (*p)(T) = &N::pick;
  return p(x);
}
namespace N {
int pick(int) { return 0; }
}
int main() { return run(1); }
