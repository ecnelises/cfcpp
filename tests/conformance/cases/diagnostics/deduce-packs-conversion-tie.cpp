/* cf-test
purpose = "Constraints do not order ordinary members with distinct parameter types"
clauses = ["temp.constr.order","over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template <class T> struct S {
  int f(long long) const { return 0; }
  int f(unsigned long long) const
    requires(sizeof(T) > 0)
  {
    return 42;
  }
};
int main() {
  return S<int>{}.f(2); // cf-fail
}
