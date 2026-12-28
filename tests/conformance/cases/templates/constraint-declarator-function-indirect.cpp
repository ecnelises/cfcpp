/* cf-test
purpose = "Preserve the inner const pointer in a chain ending in a function."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T(T);
  int f() const
    requires A<P *const *>
  {
    return 1;
  }
  int f() const
    requires(A<T (*const *)(T)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
