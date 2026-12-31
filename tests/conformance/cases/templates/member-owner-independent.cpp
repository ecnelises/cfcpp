/* cf-test
purpose = "Deduce the member type separately from the template argument."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<class T, class M> int choose(M Box<T>::*m) {
  return int(Box<T>{42}.*m);
}
int main() { return choose(&Box<int>::value); }
