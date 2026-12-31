/* cf-test
purpose = "Keep repeated instantiations in sibling arguments independent."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class> struct W {};
template<class X, class Y = X> struct B {};
template<class, class> struct Pair {};
template<class T, class U> int pick(Pair<T, U>) { return 1; }
template<class T> int pick(Pair<W<B<T>>, W<B<T, T>>>) { return 42; }
int main() { return pick(Pair<W<B<int>>, W<B<int, int>>>{}); }
