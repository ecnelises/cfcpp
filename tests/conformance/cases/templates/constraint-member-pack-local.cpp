/* cf-test
purpose = "Expand function-local aliases independently of class alias ordering."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class... T> struct X {
  using P = Tag<T...>;
  int f() const
    requires A<P>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<T...>> && true)
  {
    using U = Tag<T...>;
    U u;
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f();
}
