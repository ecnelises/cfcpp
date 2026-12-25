/* cf-test
purpose = "A member function template can rename both heads while returning the outer parameter."
clauses = ["temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  template<class U> T get(U);
};
template<class U> template<class T> U Box<U>::get(T v) { return v; }
int main() { return Box<int>{}.get(42L); }
