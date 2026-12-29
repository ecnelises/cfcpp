/* cf-test
purpose = "The nominated namespace supplies the type when the base is dependent."
clauses = ["basic.lookup.unqual", "namespace.udir"]
mode = "run"
result = 42
*/
namespace Box {
using M = int;
}
using namespace Box;
template<class T> struct B {
  int M;
};
template<class T> struct X : B<T> {
  M a;
};
int main() { return X<int>{{1}, 42}.a; }
