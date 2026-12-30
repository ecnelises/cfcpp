/* cf-test
purpose = "A folded conditional result is not an integer literal."
clauses = ["temp.dep.candidate", "conv.ptr"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> void f(int *);
int main() {
  f<int>((true ? 0 : 0)); // cf-fail
  return 42;
}
