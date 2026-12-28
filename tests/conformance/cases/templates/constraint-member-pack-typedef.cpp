/* cf-test
purpose = "Bind a typedef through the injected class name."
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
    requires A<X::P>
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
