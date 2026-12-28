/* cf-test
purpose = "Keep expansion of a following method parameter list independent of ordering."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);
template<class... T> struct X {
  typedef Tag<T...> P;
  int f() const
    requires A<P>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<T...>> && true)
  {
    using Q = Tag<T...>;
    Q q;
    return 42;
  }
  int g(T... args) { return sizeof...(args); }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f();
}
