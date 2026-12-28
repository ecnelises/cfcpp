/* cf-test
purpose = "Keep an array bound on the last declarator after an empty expansion."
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
    requires A<Q>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<T...>[2]> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<>;
  return Instance{}.f();
}
