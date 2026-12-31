/* cf-test
purpose = "Resolve the member alias in an out-of-class definition."
clauses = ["dcl.init"]
mode = "run"
result = 42
*/
template<class T> struct Stream {
  using pos_type = typename T::pos_type;
  pos_type seek();
};
template<class T> typename Stream<T>::pos_type Stream<T>::seek() {
  pos_type fail(-1);
  return fail;
}
struct Traits {
  using pos_type = long;
};
int main() { return 43 + Stream<Traits>{}.seek(); }
