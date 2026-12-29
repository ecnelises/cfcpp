/* cf-test
purpose = "Distinguish long and int constant template parameters."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.friend.function"
*/
namespace L {
template<class T, int N> int f(T t) { return t.n + N; }
} // namespace L
class X {
  template<class U, long M> friend int L::f(U); // cf-fail
  int n = 40;
};
int main() { return 42; }
