export module attach_cross_fdiff;
export template<class T>
  requires(sizeof(T) > 1)
int f(T x) {
  return x;
}
