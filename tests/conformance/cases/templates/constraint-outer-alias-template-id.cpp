/* cf-test
purpose = "A class template specialization and a member alias for it have one mapping."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct Box {};
template<class T> struct X {
  using Q = Box<T>;
  int f(int v) const
    requires A<Box<T>>
  {
    return 1;
  }
  int f(int v) const
    requires(A<Q> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
