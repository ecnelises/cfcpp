/* cf-test
purpose = "Use a typedef and an alias on opposite sides of a member template."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);
template<class... T> struct X {
  typedef Tag<T...> P;
  template<class U> struct A0 {};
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
