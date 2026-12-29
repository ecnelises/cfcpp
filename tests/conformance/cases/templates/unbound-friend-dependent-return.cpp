/* cf-test
purpose = "Parsing a dependent elaborated return type must not instantiate the result while identifying a friend function template."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
template<class T> struct R {
  T a;
};
struct X {
  template<class U> friend struct R<U> make(U);
};
int main() { return 42; }
