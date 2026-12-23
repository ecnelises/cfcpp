/* cf-test
purpose = "Recover a pack from a member alias in an implicit deduction guide."
clauses = ["over.match.class.deduct","temp.deduct"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct L {
  int value;
};
template <class U, class... T> struct Box {
  using B = L<T...>;
  U value;
  Box(U i, B b) : value(i + b.value) {}
};
int main() {
  Box b(19, L<int, long>{23});
  return b.value;
}
