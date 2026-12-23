/* cf-test
purpose = "Check a qualified constraint on a non-template member at overload selection"
clauses = ["temp.constr.decl","temp.constr.order"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Rule {
  static constexpr bool available = sizeof(T) > 1;
};
template <class U> struct C {
  constexpr int get() const
    requires Rule<U>::available
  {
    return 42;
  }
  constexpr int get() const { return 0; }
};
int main() { return C<int>{}.get() + C<char>{}.get(); }
