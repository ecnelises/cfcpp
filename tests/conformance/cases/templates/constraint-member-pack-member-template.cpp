/* cf-test
purpose = "Retain mapping positions across a member template declaration."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class... T> struct X {
  using P = Tag<T...>;
  template<class V> struct W {};
  using Q = P *;
  int f() const
    requires A<Q>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<T...> *> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f();
}
