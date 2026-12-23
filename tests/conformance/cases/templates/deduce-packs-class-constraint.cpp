/* cf-test
purpose = "Constraints from the class do not make an ordinary member more constrained"
clauses = ["temp.constr.order","over.match.best"]
mode = "run"
result = 42
hosted = false
*/
template <class T>
  requires(sizeof(T) > 0)
struct S {
  int f() const { return 0; }
  int f() const
    requires(sizeof(T) == 4)
  {
    return 42;
  }
};
int main() { return S<int>{}.f(); }
