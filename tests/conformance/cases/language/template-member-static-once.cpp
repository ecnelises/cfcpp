/* cf-test
purpose = "Do not perform dynamic initialization of unused static data members."
clauses = ["temp.inst","temp.static","basic.start.dynamic"]
mode = "run"
result = 42
*/
int count;
template <class T> struct X {
  static int id;
};
template <class T> int X<T>::id = ++count;
X<char> q;
int main() { return X<int>::id + count + 40; }
