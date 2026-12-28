/* cf-test
purpose = "Preserve noexcept in a non-dependent function type."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

using P = int(int) noexcept;

template<class T> struct X {
  int f() const
    requires A<P *>
  {
    return 1;
  }
  int f() const
    requires(A<int (*)(int) noexcept> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
