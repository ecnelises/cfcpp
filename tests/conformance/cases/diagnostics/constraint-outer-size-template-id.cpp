/* cf-test
purpose = "Do not substitute the class argument in a nested type operand of sizeof."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<class T> struct Box {};
template<class T> struct X {
  template<class V>
  int f(V v) const
    requires Count<sizeof(Box<T>)>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Count<1> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
