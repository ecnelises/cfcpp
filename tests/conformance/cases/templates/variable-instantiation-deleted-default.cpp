/* cf-test
purpose = "An extern instantiation need not call a deleted default constructor."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct S {
  S() = delete;
};
template<class T> T v;
extern template S v<S>;
int main() { return 42; }
