/* cf-test
purpose = "Only instantiate the nested body for the specialization that needs it."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  typename T::tag t;
};
struct Y {
  using tag = int;
};
int main() {
  X<int> x;
  X<Y>::S s{42};
  return s.t;
}
