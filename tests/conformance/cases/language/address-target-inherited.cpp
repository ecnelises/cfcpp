/* cf-test
purpose = "An inherited operator supplies the target of an overload expression."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
template <class T> T add(T a) { return a + 2; }
struct Base {
  int operator<<(int (*p)(int)) const { return p(40); }
};
struct D : Base {};
int main() { return D{} << add; }
