/* cf-test
purpose = "A field does not hide an explicitly global alias."
clauses = ["basic.lookup.unqual", "basic.lookup.qual"]
mode = "run"
result = 42
*/
using M = int;
template<class T> struct X {
  int M;
  ::M a;
};
int main() { return sizeof(X<int>) ? 42 : 0; }
