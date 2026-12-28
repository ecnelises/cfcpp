/* cf-test
purpose = "Apply constraint subsumption to corresponding result patterns and order a specialized pointer pattern before comparing constraints."
clauses = ["temp.deduct.conv", "temp.deduct.partial", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class T> concept Sized = sizeof(T) > 0;
template<class T> concept Large = Sized<T> && sizeof(T) >= 4;
struct Source {
  template<Sized T> operator T() const { return 0; }
  template<class U> operator U() const requires Large<U> { return 12; }
};
struct Pointer {
  int n;
  template<Large T> operator T *() { return nullptr; }
  template<Sized U> operator const U *() { return &n; }
};
int main() {
  int n = Source{};
  Pointer p{30};
  const int *value = p;
  return value ? *value + n : 1;
}
