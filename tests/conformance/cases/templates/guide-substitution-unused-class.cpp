/* cf-test
purpose = "Form a losing guide's return type without instantiating its class body."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct X {
  static_assert(sizeof(T) != 1);
  int data;
  X(int x) : data(x) {}
};
template <class T> X(T) -> X<char>;
X(int) -> X<long>;
int main() {
  X x(42);
  return x.data;
}
