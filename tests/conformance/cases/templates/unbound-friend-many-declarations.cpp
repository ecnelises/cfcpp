/* cf-test
purpose = "A later friend declaration can reuse an already bound class primary."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
struct X {
  template<class> friend struct F;
};
template<class U> struct F {};
struct Y {
  template<class> friend struct F;
};
int main() { return 42; }
