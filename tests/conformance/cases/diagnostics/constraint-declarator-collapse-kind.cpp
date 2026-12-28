/* cf-test
purpose = "Distinguish a collapsed lvalue reference from a direct rvalue reference."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T (&)[2];
  int f() const
    requires A<P &&>
  {
    return 1;
  }
  int f() const
    requires(A<T (&&)[2]> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
