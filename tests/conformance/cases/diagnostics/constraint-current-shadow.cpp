/* cf-test
purpose = "An unrelated fixed type does not replace the injected member mapping."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

struct X {
  using P = int;
};
namespace N {
template<class T> struct X {
  using P = T;
  int f() const
    requires A<X::P>
  {
    return 1;
  }
  int f() const
    requires(A<int> && true)
  {
    return 42;
  }
};
} // namespace N
int main() {
  using Instance = N::X<int>;
  return Instance{}.f(); // cf-fail
}
