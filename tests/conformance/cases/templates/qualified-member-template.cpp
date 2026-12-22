/* cf-test
purpose = "A static function template may first be named through a class template specialization"
clauses = ["class.static.mfct","temp.mem"]
mode = "run"
result = 42
*/
template <class T> struct X {
  template <class U> static int get(U x) { return x; }
};
int main() { return X<long>::get(42); }
