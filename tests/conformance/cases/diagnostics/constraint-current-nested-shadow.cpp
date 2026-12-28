/* cf-test
purpose = "Inner and outer aliases with the same name can denote different types."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T;
  struct Y {
    using P = T *;
    int f() const
      requires A<Y::P>
    {
      return 1;
    }
    int f() const
      requires(A<X::P> && true)
    {
      return 42;
    }
  };
};

int main() {
  using Instance = X<int>::Y;
  return Instance{}.f(); // cf-fail
}
