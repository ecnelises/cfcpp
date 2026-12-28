/* cf-test
purpose = "Collapse a reference to an existing lvalue reference to a function."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T (&)(T);
  int f() const
    requires A<P &&>
  {
    return 1;
  }
  int f() const
    requires(A<T (&)(T)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
