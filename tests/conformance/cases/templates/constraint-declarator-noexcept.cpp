/* cf-test
purpose = "Preserve the exception specification of a function pointer."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T(T) noexcept;
  int f() const
    requires A<P *>
  {
    return 1;
  }
  int f() const
    requires(A<T (*)(T) noexcept> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
