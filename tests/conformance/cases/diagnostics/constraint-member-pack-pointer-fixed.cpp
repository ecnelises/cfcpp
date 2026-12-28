/* cf-test
purpose = "Keep the expansion in a pointer typedef distinct from fixed types."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);
template<class... T> struct X {
  typedef Tag<T...> *P;
  int f() const
    requires A<P>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<int, char> *> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f(); // cf-fail
}
