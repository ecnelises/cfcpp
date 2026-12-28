/* cf-test
purpose = "Preserve the implicit object qualification of a dependent member function."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T() const;
  int f() const
    requires A<P X::*>
  {
    return 1;
  }
  int f() const
    requires(A<T (X::*)()> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
