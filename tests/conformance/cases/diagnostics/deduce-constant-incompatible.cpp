/* cf-test
purpose = "Exclude a specialization when the declared type of a constant conflicts with another deduction."
clauses = ["temp.deduct.type", "temp.type"]
mode = "diagnose"
code = "E.lookup.member"
*/
template<class, auto> struct S {};
template<class T, T N> struct S<T, N> {
  T value = N;
};
int main() { return S<unsigned, 42>{}.value; } // cf-fail
