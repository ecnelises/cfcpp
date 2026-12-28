/* cf-test
purpose = "Use a pack-expanded specialization as the element of an array alias."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class... T> struct X {
  using P = Tag<T...>[3];
  int f() const
    requires A<X::P>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<T...>[3]> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f();
}
