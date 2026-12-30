/* cf-test
purpose = "Accept a class template with supplied arguments."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
template<class T> struct B {
  T x;
};
using X = B<int>;
int main() {
  X a{42};
  return a.x;
}
