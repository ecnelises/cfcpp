/* cf-test
purpose = "A repeated constraint on a pair of template parameters retains its argument order."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T, class U>
concept OK = sizeof(T) >= sizeof(U);
template<class T, class U>
  requires(OK<T, U> && sizeof(U) > 1)
struct Box {
  template<class A, class B>
    requires(OK<A, B> && sizeof(B) > 1)
  friend struct Box;

private:
  static constexpr int value = 42;

public:
  int read() const { return Box<int, short>::value; }
};
int main() { return Box<long long, int>{}.read(); }
