/* cf-test
purpose = "Preserve the enclosing typedef in the presence of a nested alias."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);
template<class... T> struct X {
  typedef Tag<T...> P;
  struct Inner {
    using P = Tag<T *...>;
  };
  int f() const
    requires A<P>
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
