/* cf-test
purpose = "End a reference to an array parameter at its own comma."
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
    requires A<T (*)(P &, int)>
  {
    return 1;
  }
  int f() const
    requires(A<T (*)(T (&)[3], int)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
