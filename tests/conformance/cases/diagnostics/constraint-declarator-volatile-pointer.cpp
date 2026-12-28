/* cf-test
purpose = "Distinguish an unqualified pointer from a volatile pointer to the same function."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T (*)(T);
  int f() const
    requires A<volatile P>
  {
    return 1;
  }
  int f() const
    requires(A<T (*)(T)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
