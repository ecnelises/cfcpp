/* cf-test
purpose = "A reference parameter can refer to an uninstantiated class."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct Check {
  static_assert(sizeof(T) > 10);
};
void f(const Check<int> &);
int main() { return 42; }
