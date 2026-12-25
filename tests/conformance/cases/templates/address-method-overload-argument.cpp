/* cf-test
purpose = "An outer call uses a pointer-to-member parameter as an address target."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
struct Box { template<class T> int get(T v) { return v + 2; } };
int apply(int (Box::*p)(int)) {
  Box b;
  return (b.*p)(40);
}
int main() { return apply(&Box::get); }
