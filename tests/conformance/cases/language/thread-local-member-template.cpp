/* cf-test
purpose = "Inline thread data members are instantiated separately for each class specialization."
clauses = ["basic.stc.thread", "class.static.data", "temp.inst"]
mode = "run"
result = 42
hosted = true
*/
template <class T> struct S {
  static inline thread_local int x = sizeof(T);
};
int main() {
  S<int>::x += 30;
  return S<int>::x + S<long long>::x;
}
