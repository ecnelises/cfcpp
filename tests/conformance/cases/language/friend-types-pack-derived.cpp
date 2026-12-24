/* cf-test
purpose = "Allow incomplete specializations to derive from the granting class."
clauses = ["class.friend", "temp.variadic", "temp.inst"]
mode = "run"
result = 42
years = [26]
*/
template <class T> struct Read;
template <class... T> class X {
  friend Read<T>...;
  int n = 21;
};
template <class T> struct Read : X<int, long> {
  int get() { return this->n; }
};
int main() { return Read<int>{}.get() + Read<long>{}.get(); }
