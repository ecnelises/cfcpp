/* cf-test
purpose = "Distinguish the expansion from the supplied concrete arguments."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "diagnose"
code = "E.overload.ambiguous"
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
    requires(A<Tag<int, char>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f(); // cf-fail
}
