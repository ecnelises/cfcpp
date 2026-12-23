/* cf-test
purpose = "Select the default constructor only for an empty argument pack."
clauses = ["temp.variadic","dcl.ambig.res"]
mode = "run"
result = 42
*/
struct S {
  int i;
  S() : i(20) {}
  S(int j) : i(j) {}
};
template <class... A> int test(A... args) {
  S obj(args...);
  return obj.i;
}
int main() { return test() + test(22); }
