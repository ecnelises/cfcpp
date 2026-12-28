/* cf-test
purpose = "Retain lookup of an unrelated global type with the same spelling."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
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
    requires A<::X::P>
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
  return Instance{}.f();
}
