/* cf-test
purpose = "Distinguish an unqualified pointer to a function from a const pointer."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T(T);
  int f() const
    requires A<P *>
  {
    return 1;
  }
  int f() const
    requires(A<T (*const)(T)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
