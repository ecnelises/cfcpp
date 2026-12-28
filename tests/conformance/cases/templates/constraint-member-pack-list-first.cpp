/* cf-test
purpose = "Retain the first declaration in a shared typedef."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);
template<class... T> struct X {
  typedef Tag<T...> V, *P, Q[2];
  int f() const
    requires A<V>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<T...>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f();
}
