/* cf-test
purpose = "A pointer variable template keeps its grouped pointer declarator."
clauses = ["dcl.meaning", "dcl.ptr"]
mode = "run"
result = 42
*/
template<class T> T (*pointer)(T) = nullptr;
int f(int a) { return a; }
int main() {
  pointer<int> = f;
  return pointer<int>(42);
}
