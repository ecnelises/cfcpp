/* cf-test
purpose = "Deduce through an alias for the class owning a member."
clauses = ["temp.deduct.type", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<class T> using Alias = Box<T>;
template<class T> int choose(T Alias<T>::*m) { return Box<T>{42}.*m; }
int main() { return choose(&Box<int>::value); }
