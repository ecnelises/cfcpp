template<class T> struct X {
  int n;
  bool operator==(const X &) const;
};
extern template struct X<int>;
template<class T> bool X<T>::operator==(const X &) const = default;
template struct X<int>;
