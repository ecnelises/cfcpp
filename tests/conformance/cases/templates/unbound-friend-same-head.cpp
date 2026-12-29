/* cf-test
purpose = "Two unqualified friend declarations can name one primary without binding it."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
struct S {
  template<class> friend struct F;
};
struct B {
  template<class> friend struct F;
};
int main() { return 42; }
