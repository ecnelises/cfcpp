/* cf-test
purpose = "An inaccessible overload whose signature does not match is harmless."
clauses = ["over.over", "class.access"]
mode = "run"
result = 42
*/
class Box {
  template<class T> int get(T*) { return 0; }
public:
  template<class T> int get(T) { return 42; }
};
int main() {
  int (Box::*p)(int) = &Box::get;
  Box b;
  return (b.*p)(2);
}
