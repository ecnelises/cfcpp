/* cf-test
purpose = "Defining a null pointer does not instantiate its pointee class."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct Check {
  static_assert(sizeof(T) > 10);
};
Check<int> *p = nullptr;
int main() { return p ? 0 : 42; }
