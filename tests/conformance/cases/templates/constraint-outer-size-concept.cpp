/* cf-test
purpose = "Match a direct size query against a composed parameter mapping."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<class T>
concept Kind = Count<sizeof(T)>;
template<class T> struct X {
  int f(int v) const
    requires Count<sizeof(T)>
  {
    return 1;
  }
  int f(int v) const
    requires(Kind<T> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
