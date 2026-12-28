/* cf-test
purpose = "Qualify array elements through a trailing const on the alias."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T[3];
  int f() const
    requires A<P const *>
  {
    return 1;
  }
  int f() const
    requires(A<const T (*)[3]> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
