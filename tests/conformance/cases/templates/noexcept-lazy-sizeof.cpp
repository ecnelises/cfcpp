/* cf-test
purpose = "A class can be complete before a member's exception condition is needed."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct X {
  X(int n) noexcept(T::missing);
};
int main() { return sizeof(X<int>) ? 42 : 0; }
