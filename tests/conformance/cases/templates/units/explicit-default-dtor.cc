inline int count;
struct V {
  ~V() { count += 42; }
};
template<class T> struct X {
  V v;
  ~X();
};
extern template struct X<int>;
template<class T> X<T>::~X() = default;
template struct X<int>;
