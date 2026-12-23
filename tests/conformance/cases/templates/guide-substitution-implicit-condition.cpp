/* cf-test
purpose = "The fictional function inherits the constructor's conditional explicit specifier."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Wrap {
  T value;
  explicit(sizeof(T) == 1) Wrap(T n) : value(n) {}
};
int main() {
  Wrap a = 42;
  Wrap b(static_cast<char>(42));
  return a.value == b.value ? 42 : 1;
}
