/* cf-test
purpose = "Merge const and volatile on a pointer alias."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T *volatile;
  int f() const
    requires A<const P>
  {
    return 1;
  }
  int f() const
    requires(A<T *const volatile> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
