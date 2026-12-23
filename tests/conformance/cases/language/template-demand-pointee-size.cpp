/* cf-test
purpose = "A pointer type-id in sizeof needs no pointee definition."
clauses = ["temp.inst","expr.sizeof"]
mode = "run"
result = 42
*/
template <class T> struct A {
  static_assert(sizeof(T) > 8);
};
int main() { return sizeof(A<int> *) == sizeof(void *) ? 42 : 0; }
