/* cf-test
purpose = "A constrained primary grants access to specializations with a different type argument."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T>
concept Good = sizeof(T) > 1;
template<class T>
  requires Good<T>
class Box {
  template<class U>
    requires Good<U>
  friend class Box;
  T value;

public:
  Box(T x) : value(x) {}
  template<class U> T read(const Box<U> &other) const { return other.value; }
};
int main() { return Box<long>(1).read(Box<int>(42)); }
