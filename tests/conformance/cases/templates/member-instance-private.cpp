/* cf-test
purpose = "An explicit instantiation can name a private member template and an otherwise inaccessible type."
clauses = ["temp.explicit", "class.access"]
mode = "run"
result = 42
*/
class S {
  using Word = int;
  template<class T> int f(T n) { return n; }
public:
  int read() { return f(42); }
};
template int S::f<S::Word>(S::Word);
int main() { return S{}.read(); }
