/* cf-test
purpose = "Compare constrained conversion functions before substituting the class argument."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  operator int() const
    requires A<T>
  {
    return 1;
  }
  operator int() const
    requires(A<int> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}; // cf-fail
}
