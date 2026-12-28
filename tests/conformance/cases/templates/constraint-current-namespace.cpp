/* cf-test
purpose = "Compare a globally qualified member in the presence of an unrelated global class."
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
    requires A<::N::X<T>::P>
  {
    return 1;
  }
  int f() const
    requires(A<T> && true)
  {
    return 42;
  }
};
} // namespace N
int main() {
  using Instance = N::X<int>;
  return Instance{}.f();
}
