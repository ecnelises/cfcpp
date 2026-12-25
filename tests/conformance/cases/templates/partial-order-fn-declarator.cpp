/* cf-test
purpose = "Order constrained function templates using function-pointer declarators and dependent non-type expressions with renamed parameters."
clauses = ["temp.deduct.partial", "temp.constr.order"]
mode = "run"
result = 42
*/
template <class T, int N> struct Arr {
  T data[N];
};
template <int N> struct Tag {};

template <class T, int N> constexpr int pick(Arr<T, N + 1>, Tag<N>) {
  return 1;
}
template <class U, int M>
  requires(M >= 2)
constexpr int pick(Arr<U, M + 1>, Tag<M>) {
  return 20;
}

template <class R, class A> constexpr int call_kind(R (*)(A)) { return 2; }
template <class R, class A>
  requires(sizeof(A) >= 4)
constexpr int call_kind(R (*)(A)) {
  return 22;
}

int inc(int x) { return x + 1; }

int main() {
  Arr<int, 3> arr{};
  return pick(arr, Tag<2>{}) + call_kind(&inc);
}
