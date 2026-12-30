namespace N {
template<class T> struct X {
  int n = 42;
  X();
};
} // namespace N
extern template struct N::X<int>;
template<class T> N::X<T>::X() = default;
template struct N::X<int>;
