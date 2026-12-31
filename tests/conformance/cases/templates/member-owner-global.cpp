/* cf-test
purpose = "Deduce an owner named through a globally qualified template-id."
clauses = ["dcl.mptr", "temp.deduct.call"]
mode = "run"
result = 42
*/
namespace lib {
template<class> struct C {
  int value;
};
} // namespace lib
template<class T> int get(int ::lib::C<T>::*p) { return lib::C<T>{42}.*p; }
int main() { return get(&lib::C<int>::value); }
