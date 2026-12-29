/* cf-test
purpose = "A field in a dependent specialization cannot change the earlier binding."
clauses = ["basic.lookup.unqual", "temp.dep"]
mode = "run"
result = 42
*/
using M = int;
template<class T> struct B {
  int M;
};
template<class T> struct X : B<T> {
  M a;
};
int main() { return X<int>{{1}, 42}.a; }
