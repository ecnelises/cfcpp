/* cf-test
purpose = "A matching primary becomes visible with its first namespace declaration."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
struct S {
  template<class> friend struct F;
};
template<class> struct F {};
int main() { return 42; }
